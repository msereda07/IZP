#!/bin/bash

# ================================================================
#     FLOWS — FULL COLOR TEST SUITE (compile + 12 tests)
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

# ================================================================
# Compile program
# ================================================================
echo -e "${BLUE}${BOLD}==> COMPILING flows.c${RESET}"
echo "cc -std=c11 -Wall -Wextra -Werror -pedantic flows.c -o flows -lm -g"

cc -std=c11 -Wall -Wextra -Werror -pedantic flows.c -o flows -lm -g
STATUS=$?

if [ $STATUS -eq 0 ]; then
    echo -e "${GREEN}${BOLD}✔ Compilation successful!${RESET}"
else
    echo -e "${RED}${BOLD}✘ Compilation failed — tests aborted.${RESET}"
    exit 1
fi

echo


# ================================================================
# Helper function for running a test
# ================================================================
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

# ================================================================
# Prepare data files
# ================================================================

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

# Three flows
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

# Invalid IP format
cat > "$TESTDIR/badip.txt" <<EOF
count=2
10 999.999.999.999 1.1.1.1 1000 5 10 0.1
11 1.1.1.1 2.2.2.2 2000 6 20 0.2
EOF

# Empty file
echo "" > "$TESTDIR/empty.txt"

# Zero bytes, zero duration, zero packets
cat > "$TESTDIR/zeros.txt" <<EOF
count=2
1 1.1.1.1 2.2.2.2 0 0 0 0.0
2 1.1.1.2 2.2.2.3 10 1 1 0.1
EOF

# Very large numbers
cat > "$TESTDIR/large.txt" <<EOF
count=2
1 1.1.1.1 2.2.2.2 999999999 2000000 500000 0.5
2 1.1.1.2 2.2.2.3 5 1 1 0.1
EOF

# ================================================================
# Test Cases (12 tests)
# ================================================================

run_test "1) No arguments" "$EXE"

run_test "2) Missing input file" "$EXE $TESTDIR/no_such.txt 2 1 1 1 1"

run_test "3) Valid clustering (example, N=2)" "$EXE $TESTDIR/data1.txt 2 1 1 1 1"

run_test "4) No N → print one-flow clusters" "$EXE $TESTDIR/data1.txt"

run_test "5) Invalid header (count=X)" "$EXE $TESTDIR/badheader.txt 2 1 1 1 1"

run_test "6) N > number of flows" "$EXE $TESTDIR/three.txt 10 1 1 1 1"

run_test "7) Single flow file" "$EXE $TESTDIR/oneflow.txt 1 1 1 1 1"

run_test "8) Invalid IP format" "$EXE $TESTDIR/badip.txt 2 1 1 1 1"

run_test "9) Empty file" "$EXE $TESTDIR/empty.txt 2 1 1 1 1"

run_test "10) Zero-byte/zero-duration flows" "$EXE $TESTDIR/zeros.txt 2 1 1 1 1"

run_test "11) Very large values" "$EXE $TESTDIR/large.txt 2 1 1 1 1"

run_test "12) Zero weights (all WB WT WD WS = 0)" "$EXE $TESTDIR/data1.txt 2 0 0 0 0"

echo -e "${GREEN}${BOLD}All tests finished.${RESET}"
