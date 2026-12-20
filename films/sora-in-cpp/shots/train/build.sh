#!/bin/bash
set -eu
cd "$(dirname "$0")"
case "$(uname -s)" in Darwin) link=-flto;; *) link=;; esac
"${CXX:-c++}" -std=c++20 -Wall -Wextra -O3 -ffp-contract=fast $link -DNDEBUG -DTRAIN_SAMPLES="${TRAIN_SAMPLES:-8}" main.cpp -o train
