/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | Copyright (C) 2026 OpenCFD Ltd. / Antigravity
     \\/     M anipulation  |
-------------------------------------------------------------------------------
Application
    setGradedPorosity

Description
    Constructs the spatial porosity field epsilon(x, y, z) on the computational
    mesh according to the RFB Ortiz model requirements:
      - Region 3 (Free channel, x < 0.55 mm): epsilon = 1.0
      - Region 1 (Under-rib, x in [0.8, 4.02 mm], y in [-0.5, 0] and [0.8, 1.3] mm):
          epsilon = epsilon_rib (0.88)
      - Region 2 (Under-channel, x in [0.55, 4.02 mm], y in [0, 0.8 mm]):
          epsilon_canal(x) = eps_in - ((eps_in - eps_out) / thickness) * (x - x_channel_interface)
          with thickness = 3.47 mm, x_channel_interface = 0.55 mm (0.00055 m)
          ranging from 0.94 at x = 0.55 mm to 0.88 at x = 4.02 mm.
    Writes both 'porosity' and 'epsilon' fields to the active time directory.
\*---------------------------------------------------------------------------*/

#include "fvCFD.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

int main(int argc, char *argv[])
{
    argList::addNote
    (
        "Sets spatially-graded porosity field for redox flow battery electrode"
    );

    #include "setRootCase.H"
    #include "createTime.H"
    #include "createMesh.H"

    Info<< nl << "Reading constant/microstructureProperties..." << endl;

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

    word porosityModel("graded");
    if (microstructureProperties.found("porosityModel"))
    {
        porosityModel = microstructureProperties.get<word>("porosityModel");
    }
    Info<< "  porosityModel: " << porosityModel << endl;

    // Read epsilon_rib (default 0.88)
    scalar epsRib = 0.88;
    if (microstructureProperties.found("epsilon_rib"))
    {
        ITstream& is = microstructureProperties.lookup("epsilon_rib");
        token tok(is);
        if (tok.isNumber())
        {
            epsRib = tok.number();
            Info<< "  epsilon_rib: " << epsRib << " (numerical value)" << endl;
        }
        else if (tok.isWord() && tok.wordToken() == "PENDING_USER_VALUE")
        {
            epsRib = 0.88;
            Info<< "  epsilon_rib: PENDING_USER_VALUE (using user-specified 0.88)" << endl;
        }
        else
        {
            epsRib = microstructureProperties.get<scalar>("epsilon_rib");
            Info<< "  epsilon_rib: " << epsRib << endl;
        }
    }
    else
    {
        Info<< "  epsilon_rib not found; defaulting to 0.88" << endl;
    }

    // Linear gradient parameters across the electrode (0.55 to 4.02 mm)
    scalar epsIn = 0.94;
    scalar epsOut = 0.88;
    scalar electrodeThickness = 3.47e-3; // 3.47 mm gradient length

    if (microstructureProperties.found("epsilon_channel_in"))
    {
        epsIn = microstructureProperties.get<scalar>("epsilon_channel_in");
    }
    if (microstructureProperties.found("epsilon_channel_out"))
    {
        epsOut = microstructureProperties.get<scalar>("epsilon_channel_out");
    }
    if (microstructureProperties.found("electrodeThickness"))
    {
        electrodeThickness = microstructureProperties.get<scalar>("electrodeThickness");
    }

    Info<< "  Under-channel profile: eps_in = " << epsIn
        << ", eps_out = " << epsOut
        << ", thickness = " << electrodeThickness << " m" << endl;

    // Geometric bounds (meters) - Ortiz BaseCase dimensions
    scalar xChannelInterface = 0.00055; // Free-channel/electrode interface at x = 0.55 mm
    scalar xMembraneInterface = 0.00402; // Membrane at x = 4.02 mm
    scalar yChannelMin = 0.0;
    scalar yChannelMax = 0.0008;        // Channel width: 0.8 mm
    scalar yRibLeftMin = -0.0005;
    scalar yRibLeftMax = 0.0;
    scalar yRibRightMin = 0.0008;
    scalar yRibRightMax = 0.0013;

    if (microstructureProperties.found("geometry"))
    {
        const dictionary& geomDict = microstructureProperties.subDict("geometry");
        xChannelInterface = geomDict.lookupOrDefault<scalar>("xChannelInterface", 0.00055);
        xMembraneInterface = geomDict.lookupOrDefault<scalar>("xMembraneInterface", 0.00402);
        yChannelMin = geomDict.lookupOrDefault<scalar>("yChannelMin", 0.0);
        yChannelMax = geomDict.lookupOrDefault<scalar>("yChannelMax", 0.0008);
        yRibLeftMin = geomDict.lookupOrDefault<scalar>("yRibLeftMin", -0.0005);
        yRibLeftMax = geomDict.lookupOrDefault<scalar>("yRibLeftMax", 0.0);
        yRibRightMin = geomDict.lookupOrDefault<scalar>("yRibRightMin", 0.0008);
        yRibRightMax = geomDict.lookupOrDefault<scalar>("yRibRightMax", 0.0013);
    }

    Info<< "  Geometry limits:" << nl
        << "    xChannelInterface: " << xChannelInterface << " m" << nl
        << "    xMembraneInterface: " << xMembraneInterface << " m" << nl
        << "    yChannel: [" << yChannelMin << ", " << yChannelMax << "] m" << nl
        << "    yRibLeft: [" << yRibLeftMin << ", " << yRibLeftMax << "] m" << nl
        << "    yRibRight: [" << yRibRightMin << ", " << yRibRightMax << "] m" << endl;

    Info<< nl << "Initializing field 'porosity'..." << endl;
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

    const scalar tol = 1e-7;
    label nChannelCells = 0;
    label nUnderChannelCells = 0;
    label nUnderRibCells = 0;

    forAll(mesh.cells(), cellI)
    {
        const vector& C = mesh.C()[cellI];
        const scalar x = C.x();
        const scalar y = C.y();

        if (porosityModel == "uniform")
        {
            // Uniform baseline porosity in the porous region (x >= 0.55 mm)
            if (x >= xChannelInterface - tol && x <= xMembraneInterface + tol)
            {
                dimensionedScalar epsUniform("eps", dimless, microstructureProperties);
                porosity[cellI] = epsUniform.value();
                nUnderChannelCells++;
            }
            else
            {
                porosity[cellI] = 1.0;
                nChannelCells++;
            }
        }
        else // graded
        {
            if (x < xChannelInterface - tol)
            {
                // Region 3: Free channel (x < 0.55 mm) -> epsilon = 1.0
                porosity[cellI] = 1.0;
                nChannelCells++;
            }
            else if (x >= xChannelInterface - tol && x <= xMembraneInterface + tol)
            {
                // Inside the porous region (x in [0.55, 4.02 mm])
                if (y >= yChannelMin - tol && y <= yChannelMax + tol)
                {
                    // Region 2: Under-channel linear gradient (x in [0.55, 4.02 mm])
                    scalar xLocal = x - xChannelInterface;
                    if (xLocal < 0.0) xLocal = 0.0;
                    if (xLocal > electrodeThickness) xLocal = electrodeThickness;

                    scalar eps = epsIn - ((epsIn - epsOut) / electrodeThickness) * xLocal;
                    porosity[cellI] = eps;
                    nUnderChannelCells++;
                }
                else if ((y >= yRibLeftMin - tol && y <= yRibLeftMax + tol) ||
                         (y >= yRibRightMin - tol && y <= yRibRightMax + tol))
                {
                    // Region 1: Under-rib constant porosity = 0.88
                    porosity[cellI] = epsRib;
                    nUnderRibCells++;
                }
                else
                {
                    // Boundary/outside rib region: default to under-rib
                    porosity[cellI] = epsRib;
                    nUnderRibCells++;
                }
            }
            else
            {
                // Beyond membrane or elsewhere
                porosity[cellI] = 1.0;
                nChannelCells++;
            }
        }

        // Strict physical range check: 0 < porosity <= 1.0
        if (porosity[cellI] <= 0.0 || porosity[cellI] > 1.0)
        {
            FatalErrorInFunction
                << "Cell " << cellI << " at C=" << C 
                << " has non-physical porosity " << porosity[cellI]
                << " (must satisfy 0 < eps <= 1)."
                << exit(FatalError);
        }
    }

    Info<< "Cell classification summary:" << nl
        << "  Free channel cells (x < " << 1000*xChannelInterface
        << " mm, eps = 1.0): " << nChannelCells << nl
        << "  Under-channel cells (x = " << 1000*xChannelInterface
        << " to " << 1000*xMembraneInterface << " mm, graded "
        << epsIn << " -> " << epsOut << " over "
        << 1000*electrodeThickness << " mm): " << nUnderChannelCells << nl
        << "  Under-rib cells (Region 1, eps = " << epsRib << "): " << nUnderRibCells << nl
        << "  Total cells: " << mesh.nCells() << endl;

    Info<< "Writing 'porosity' field..." << endl;
    porosity.write();

    Info<< "Writing 'epsilon' field (for sampling and post-processing)..." << endl;
    volScalarField epsilon
    (
        IOobject
        (
            "epsilon",
            runTime.timeName(),
            mesh,
            IOobject::NO_READ,
            IOobject::AUTO_WRITE
        ),
        porosity
    );
    epsilon.write();

    Info<< nl << "setGradedPorosity completed successfully." << nl << endl;
    return 0;
}
