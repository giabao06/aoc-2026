#!/bin/bash

DAY=$(pwd | grep -oe 'day[0-9]*')
PART=$1
TARGET=${DAY}_part$PART

cmake -S .. -B ../target
cmake --build ../target --target $TARGET && ../target/${TARGET}
