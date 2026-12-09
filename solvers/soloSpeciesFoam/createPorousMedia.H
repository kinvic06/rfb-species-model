// Define dictionary
IOdictionary microstructureProperties
(
    IOobject
    (
        "microstructureProperties",
        runTime.constant(),
        mesh,
        IOobject::MUST_READ,
        IOobject::NO_WRITE
    )
);

// Read porosity model: uniform or graded
word porosityModel("graded");
if (microstructureProperties.found("porosityModel"))
{
    porosityModel = microstructureProperties.get<word>("porosityModel");
}
if (porosityModel != "uniform" && porosityModel != "graded")
{
    FatalIOErrorInFunction(microstructureProperties)
        << "Unsupported porosityModel '" << porosityModel
        << "'. Expected 'uniform' or 'graded'."
        << exit(FatalIOError);
}
Info<< nl << "Porous media configuration:" << nl
    << "  porosityModel: " << porosityModel << endl;

// Read tau (tortuosity) value from microstructureProperties
dimensionedScalar tau("tau", dimless, microstructureProperties);

// Read permeability value (kappa) from microstructureProperties
dimensionedScalar kappa("kappa", dimArea, microstructureProperties);

// Read mean fibre diameter (df) from microstructureProperties
dimensionedScalar df("df", dimLength, microstructureProperties);

// Read Carman-Kozeny coefficient (kCK) from microstructureProperties
dimensionedScalar kCK("kCK", dimless, microstructureProperties);

// Read forchheimer coefficient (beta) from microstructureProperties
dimensionedScalar beta("beta", dimless/dimLength, microstructureProperties);

if (df.value() <= 0.0 || kCK.value() <= 0.0 || beta.value() < 0.0)
{
    FatalIOErrorInFunction(microstructureProperties)
        << "Invalid porous-medium parameters: df=" << df.value()
        << ", kCK=" << kCK.value()
        << ", beta=" << beta.value()
        << ". Require df > 0, kCK > 0 and beta >= 0."
        << exit(FatalIOError);
}

// Extract cell zone defining porous media location if available
label nPorousCellZones = mesh.cellZones().size();
const labelList* porousCellsPtr = nullptr;
if (nPorousCellZones > 0)
{
    porousCellsPtr = &(mesh.cellZones()[0]);
}

Info<< "Initializing pore Index field (0 in channel, 1 in porous media)" << endl;
volScalarField poreIdx
(
    IOobject
    (
        "poreIdx",
        runTime.timeName(),
        mesh,
        IOobject::READ_IF_PRESENT,
        IOobject::AUTO_WRITE
    ),
    mesh,
    dimensionedScalar("poreIdx", dimless, 0.0)
);

Info<< "Initializing porosity field" << endl;
volScalarField porosity
(
    IOobject
    (
        "porosity",
        runTime.timeName(),
        mesh,
        IOobject::READ_IF_PRESENT,
        IOobject::AUTO_WRITE
    ),
    mesh,
    dimensionedScalar("porosity", dimless, 1.0)
);

volScalarField tortuosity
(
    IOobject
    (
        "tortuosity",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::AUTO_WRITE
    ),
    mesh,
    dimensionedScalar("tortuosity", dimless, 1.0)
);

volScalarField permeability
(
    IOobject
    (
        "permeability",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::AUTO_WRITE
    ),
    mesh,
    dimensionedScalar("permeability", dimArea, 1.0)
);

volScalarField forchheimerCoeff
(
    IOobject
    (
        "forchheimerCoeff",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::AUTO_WRITE
    ),
    mesh,
    dimensionedScalar("forchheimerCoeff", dimless/dimLength, 1.0)
);

volScalarField Feff
(
    IOobject
    (
        "Feff",
        runTime.timeName(),
        mesh,
        IOobject::NO_READ,
        IOobject::AUTO_WRITE
    ),
    mesh,
    dimensionedScalar("Feff", dimless, 1.0)
);

if (porosityModel == "uniform")
{
    Info<< "Applying 'uniform' porosity model (Ortiz baseline)..." << endl;
    dimensionedScalar eps("eps", dimless, microstructureProperties);
    if (eps.value() <= 0.0 || eps.value() > 1.0)
    {
        FatalIOErrorInFunction(microstructureProperties)
            << "Uniform porosity eps=" << eps.value()
            << " is outside the physical range 0 < eps <= 1."
            << exit(FatalIOError);
    }
    Info<< "  Uniform porosity eps = " << eps.value() << endl;

    scalar tauBrugg = (eps.value() >= 1.0) ? 1.0 : (1.0 / Foam::pow(eps.value(), 0.5));
    scalar perm = (eps.value() >= 1.0) ? 1.0 :
        (Foam::pow(df.value(), 2.0) * Foam::pow(eps.value(), 3.0) /
         (16.0 * kCK.value() * Foam::pow((1.0 - eps.value()), 2.0)));

    if (porousCellsPtr != nullptr)
    {
        const labelList& porousCells = *porousCellsPtr;
        forAll(porousCells, i)
        {
            label cellI = porousCells[i];
            porosity[cellI] = eps.value();
            if (eps.value() >= 1.0)
            {
                poreIdx[cellI] = 0.0;
                tortuosity[cellI] = 1.0;
                permeability[cellI] = 1.0;
                forchheimerCoeff[cellI] = 1.0;
                Feff[cellI] = 1.0;
            }
            else
            {
                poreIdx[cellI] = 1.0;
                tortuosity[cellI] = (tau.value() == 0.0) ? tauBrugg : tau.value();
                permeability[cellI] = (kappa.value() == 0.0) ? perm : kappa.value();
                forchheimerCoeff[cellI] = beta.value();
                Feff[cellI] = porosity[cellI] / tortuosity[cellI];
            }
        }
    }
}
else // graded porosity model
{
    Info<< "Applying 'graded' heterogeneous porosity model..." << endl;

    // Verify physical porosity range celda a celda
    forAll(mesh.cells(), cellI)
    {
        scalar epsVal = porosity[cellI];
        if (epsVal <= 0.0 || epsVal > 1.0)
        {
            FatalErrorInFunction
                << "Physical violation in porous media: Porosity at cell " << cellI
                << " is " << epsVal << " (must satisfy 0 < eps <= 1)."
                << exit(FatalError);
        }
    }

    // Cell-by-cell calculation of derived constitutive properties
    forAll(mesh.cells(), cellI)
    {
        scalar epsVal = porosity[cellI];

        if (epsVal >= 0.999999) // Fluid channel
        {
            poreIdx[cellI] = 0.0;
            tortuosity[cellI] = 1.0;
            permeability[cellI] = 1.0;
            forchheimerCoeff[cellI] = 1.0;
            Feff[cellI] = 1.0;
        }
        else // Porous electrode (under-channel or under-rib)
        {
            poreIdx[cellI] = 1.0;

            // Tortuosity (Bruggeman: eps^(-0.5))
            scalar tauVal = (tau.value() == 0.0) ? (1.0 / Foam::pow(epsVal, 0.5)) : tau.value();
            tortuosity[cellI] = tauVal;

            // Permeability (Kozeny-Carman)
            scalar permVal = (kappa.value() == 0.0) ?
                (Foam::pow(df.value(), 2.0) * Foam::pow(epsVal, 3.0) /
                 (16.0 * kCK.value() * Foam::pow((1.0 - epsVal), 2.0))) : kappa.value();
            permeability[cellI] = permVal;

            // Forchheimer coefficient
            forchheimerCoeff[cellI] = beta.value();

            // Effective diffusivity factor
            Feff[cellI] = epsVal / tauVal;
        }
    }
}

// Face-interpolated fields for momentum and transport schemes
surfaceScalarField porosityFaces = fvc::interpolate(porosity);
surfaceScalarField tortuosityFaces = fvc::interpolate(tortuosity);
