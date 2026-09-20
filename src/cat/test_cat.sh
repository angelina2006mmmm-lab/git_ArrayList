#!/bin/bash

FLAGS=("" "-n" "-b" "-s" "-e" "-t" "-v" "-E" "-T" "-nve" "-bs" "-nst")

FILES=("test.txt" "test_b.txt" "test_s.txt" "test_tab.txt" "test_v.txt")

for file in "${FILES[@]}"; do
    for flags in "${FLAGS[@]}"; do
        cat $flags "$file" > cat_result.txt
        ./s21_cat $flags "$file" > s21_result.txt

        if diff -q cat_result.txt s21_result.txt > /dev/null; then
            echo "PASS: $flags $file"
        else
            echo "FAIL: $flags $file"
        fi
    done
done

rm -f cat_result.txt s21_result.txt