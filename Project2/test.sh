#!/bin/bash

# ================================================================
#   FLOWS — Automated Test Suite (colorful version)
# ================================================================

EXE="./flows"
TESTDIR="./testdata"

# Colors
BOLD="\e[1m"
RESET="\e[0m"
RED="\e[31m"
GREEN="\e[32m"
YELLOW="\e[33m"
BLUE="\e[34m"
CYAN="\e[36m"

mkdir -p "$TESTDIR"

# ---------------------------------------------------------------
# Helper function to run a test
# ---------------------------------------------------------------
run_test() {
    local name="$1"
    local cmd="$2"

    echo -e "${BLUE}===============================================================${RESET}"
    echo -e "${BOLD}${CYAN}TEST:${RESET} ${BOLD}$name${RESET}"
    echo -e "${YELLOW}COMMAND:${RESET} $cmd"
    echo -e "${BLUE}---------------------------------------------------------------${RESET}"

    eval "$cmd"
    STATUS=$?

    if [ $STATUS -eq 0 ]; then
        echo -e "${GREEN}✔ Exit code: $STATUS (OK)${RESET}"
    else
        echo -e "${RED}✘ Exit code: $STATUS (ERROR)${RESET}"
    fi

    echo -e "${BLUE}===============================================================${RESET}"
    echo
}

# ---------------------------------------------------------------
# Prepare data files
# ---------------------------------------------------------------

# Example dataset
cat > "$TESTDIR/data1.txt" <<EOF
count=4
10 192.168.1.1 192.168.1.2 2000 10 20 0.05
11 10.0.0.5 10.0.0.6 4000 20 30 0.07
12 192.168.2.1 192.168.2.3 1500 8 10 0.03
13 172.16.0.10 172.16.0.11 6000 25 45 0.06
EOF

# One flow
cat > "$TESTDIR/oneflow.txt" <<EOF
count=1
20 1.1.1.1 2.2.2.2 1000 5 10 0.1
EOF

# 3 flows
cat > "$TESTDIR/three.txt" <<EOF
count=3
1 1.1.1.1 2.2.2.2 500 5 5 0.05
2 1.1.1.2 2.2.2.3 600 4 4 0.06
3 1.1.1.3 2.2.2.4 700 3 3 0.07
EOF

# Bad header
cat > "$TESTDIR/badheader.txt" <<EOF
count=X
10 1.1.1.1 2.2.2.2 1000 5 10 0.1
EOF

# ---------------------------------------------------------------
# Tests
# ---------------------------------------------------------------

run_test \
"No arguments (should show usage or error)" \
"$EXE"

run_test \
"Nonexistent input file" \
"$EXE $TESTDIR/no_file.txt 2 1 1 1 1"

run_test \
"Valid clustering on assignment example (N=2)" \
"$EXE $TESTDIR/data1.txt 2 1 1 1 1"

run_test \
"Run without N → print one-flow clusters only" \
"$EXE $TESTDIR/data1.txt"

run_test \
"Invalid header (count=X)" \
"$EXE $TESTDIR/badheader.txt 2 1 1 1 1"

run_test \
"N larger than number of flows (edge case)" \
"$EXE $TESTDIR/three.txt 10 1 1 1 1"

run_test \
"Single-flow file (trivial cluster)" \
"$EXE $TESTDIR/oneflow.txt 1 1 1 1 1"

echo -e "${GREEN}${BOLD}All tests executed.${RESET}"
