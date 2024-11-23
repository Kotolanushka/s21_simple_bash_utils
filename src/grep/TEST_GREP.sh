#!/bin/bash

# Функция для выполнения теста
run_test() {
    local description="$1"
    local flags="$2"
    local pattern="$3"
    local input="$4"

    echo -e "$input" > test.txt

    ./s21_grep $flags "$pattern" test.txt > s21_output.txt
    grep $flags "$pattern" test.txt > grep_output.txt

    if diff -q s21_output.txt grep_output.txt > /dev/null; then
        echo "PASS: $description"
    else
        echo "FAIL: $description"
        echo "Differences:"
        diff -u s21_output.txt grep_output.txt
    fi

    rm -f s21_output.txt grep_output.txt test.txt
}

# Тесты для флагов
run_test "Basic match without flags" "" "test" "This is a test\nAnother line\nTest case"
run_test "Match with -i (ignore case)" "-i" "test" "This is a test\nAnother TEST\n"
run_test "Match with -v (invert match)" "-v" "test" "This is a test\nAnother line\nTest case"
run_test "Match with -c (count matches)" "-c" "test" "This is a test\nAnother test\nFinal line"
run_test "Match with -l (file list)" "-l" "test" "This is a test\nAnother test\nFinal line"
run_test "Match with -n (line numbers)" "-n" "test" "This is a test\nAnother line\nTest case"
run_test "Match with -h (no file names)" "-h" "test" "This is a test\nAnother line\nTest case"
run_test "Match with -s (suppress errors)" "-s" "test" "This is a test\nAnother line\nTest case"
run_test "Match with -o (only matching part)" "-o" "test" "This is a test\nAnother test\n"

# Комбинированные тесты
run_test "Combined flags -i -v" "-i -v" "test" "This is a test\nAnother line\nTest case"
run_test "Combined flags -c -n" "-c -n" "test" "This is a test\nAnother test\nFinal line"
run_test "Combined flags -o -i" "-o -i" "test" "This is a test\nAnother TEST\n"

echo "-----------------------------------"
echo "All tests completed."
