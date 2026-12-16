#!/bin/sh

make -C build/main-Release clean
bear --output compile_commands.json -- make -C build/main-Release
git add --all
echo 'use flake' >.envrc
direnv allow
