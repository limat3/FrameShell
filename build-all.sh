#!/bin/bash
# Builds all three CPU versions into next (ARM64), x64 and x86 so none of them lags behind the source.
# Run this before every commit that changes the code, and copy the three folders into dist for a release.
set -e
cd "$(dirname "$0")"
OUT=next bash build.sh
OUT=x64 ARCH=x86_64 bash build.sh
OUT=x86 ARCH=i686 bash build.sh
