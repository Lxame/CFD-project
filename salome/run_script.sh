#!/bin/bash

SCRIPT_DIR=$(cd "$(dirname "$0")" && pwd)
PROJ_DIR=$(dirname "$SCRIPT_DIR")
SALOME_PATH=$(jq -r '.general.salome_path' $PROJ_DIR/settings.json)

cd $SALOME_PATH
./salome -t $SCRIPT_DIR/script.py