#!/bin/bash

SCRIPT_DIR=$(cd "$(dirname "$0")" && pwd)

cd $SCRIPT_DIR

ideasUnvToFoam ../salome/Mesh.unv
transformPoints "scale = (0.001 0.001 0.001)"
sed -i '21 s/patch/wedge/' constant/polyMesh/boundary
sed -i '27 s/patch/wedge/' constant/polyMesh/boundary
sed -i '33 s/patch/wall/'  constant/polyMesh/boundary

foamRun -solver incompressibleFluid

# good choice
# icoFoam
# pimpleFoam
# simpleFoam