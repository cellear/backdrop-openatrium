#!/bin/bash
# Run the acceptance features against the D7 baseline from build.sh.
# Usage: d7-baseline/run-behat.sh [behat args]   e.g. features/discussion.feature
# Behat takes one path at a time; with none it runs all of tests/behat/features.
docker exec -w /repo/tests/behat oad7 vendor/bin/behat --no-colors "$@"
