#!/bin/bash

# Function to execute a test
run_test() {
    local description="$1"
    local flags="$2"
    local input="$3"

    echo -e "$input" > test.txt

    ./s21_cat $flags test.txt > s21_output.txt
    cat $flags test.txt > cat_output.txt

    if diff -q s21_output.txt cat_output.txt > /dev/null; then
        echo "PASS: $description"
    else
        echo "FAIL: $description"
        echo "Differences:"
        diff -u s21_output.txt cat_output.txt
    fi

    rm -f s21_output.txt cat_output.txt test.txt
}

# Tests for basic functionality and flags
run_test "Basic output without flags" "" "This is a test\nAnother line\nEnd of file"
run_test "Show tabs with -t" "-t" "Tab\tseparated\tvalues\nAnother\tline\n"
run_test "Number non-blank lines with -b" "-b" "\nNon-blank line 1\n\nNon-blank line 2"
run_test "Show ends with -e" "-e" "This is line 1\nThis is line 2\n"
run_test "Number all lines with -n" "-n" "Line 1\nLine 2\nLine 3"
run_test "Suppress repeated empty lines with -s" "-s" "\n\n\nLine after blanks\n\n"
run_test "Show non-printing characters with -v" "-v" "Non-printing: \x01\x02\x7F\nRegular line"

# Combined tests
run_test "Combine -t and -e" "-t -e" "Tab\tand ends\nAnother line\n"
run_test "Combine -n and -b" "-n -b" "\nLine 1\n\nLine 2"
run_test "Combine -s and -n" "-s -n" "\n\nLine 1\n\n\nLine 2"

echo "-----------------------------------"
echo "All tests completed."
