#!/bin/bash
if [ $# -ne 2 ]; then
    echo "Usage: ./run.sh <number> <example|input>"
    exit 1
fi

NAME="$1"
TYPE="$2"
BASE="${NAME%%.*}"

SOURCE="${NAME}.cpp"
INPUT="${BASE}.${TYPE}"

if [[ "$TYPE" != "example" && "$TYPE" != "input" ]]; then
    echo "Error: Second argument must be a file '.example' or '.input'!"
    exit 1
fi

if [ ! -f "$SOURCE" ]; then
    echo "Error: $SOURCE not found."
    exit 1
fi

if [ ! -f "$INPUT" ]; then
    echo "Error: $INPUT not found."
    exit 1
fi

g++ "$SOURCE" -lm -Wall -o "$NAME" && ./"$NAME" "$INPUT"