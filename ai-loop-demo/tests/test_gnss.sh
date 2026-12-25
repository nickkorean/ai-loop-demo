#!/bin/bash
./gnss_sim > out.txt
max_err=$(grep -o 'err=[0-9]*' out.txt | sed 's/err=//' | sort -n | tail -1)
echo "max_err=${max_err}m"
if [ "$max_err" -le 50 ]; then echo PASS; exit 0; else echo FAIL; exit 1; fi
