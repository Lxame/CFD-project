#!/bin/bash

cd /home/matvey/repos/QtCFDProj/openfoam

ideasUnvToFoam ../salome/Mesh.unv
transformPoints "scale = (0.001 0.001 0.001)"
sed -i '21 s/patch/wedge/' constant/polyMesh/boundary
sed -i '27 s/patch/wedge/' constant/polyMesh/boundary
sed -i '33 s/patch/wall/'  constant/polyMesh/boundary

# foamRun
# rhoPimpleFoam
# pimpleFoam
# simpleFoam

# foamRun -solver incompressibleFluid

# the best
# icoFoam
pimpleFoam
# simpleFoam