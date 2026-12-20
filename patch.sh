#!/bin/bash

for p in ../irmpatches/*.patch; do
    patch -p1 --dry-run < "$p"
done
