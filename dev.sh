#!/bin/sh

echo 'use flake' >.envrc
direnv allow
git add --all
nix develop
