#!/bin/bash

for p in ../bakapatches/*.patch; do
    patch -p1 < "$p"
done
