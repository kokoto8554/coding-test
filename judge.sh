#!/bin/bash
# 사용법: bash judge.sh 1-02 [숨은입력1 숨은입력2 ...]
# 숨은 입력은 결과만 출력(정답 비교는 눈으로)
cd "$(dirname "$0")/problems/$1" || exit 1
EXE="${TMPDIR:-/tmp}/judge_$1.exe"
cat sol.cpp; echo "----"
g++ -std=c++17 -O2 -Wall sol.cpp -o "$EXE" 2>&1 || { echo "COMPILE ERROR"; exit 1; }
for i in tests/*.in; do
  timeout 2 "$EXE" < "$i" | tr -d '\r' > got.tmp; c=${PIPESTATUS[0]}
  r=$(sed 's/[ \t]*$//' got.tmp); rm -f got.tmp   # 줄 끝 공백은 무시 (실제 채점기와 같게)
  if [ $c -eq 124 ]; then echo "$i TLE"
  elif [ $c -ne 0 ]; then echo "$i RUNTIME ERROR($c)"
  elif [ "$r" == "$(tr -d '\r' < "${i%.in}.out" | sed 's/[ \t]*$//')" ]; then echo "$i PASS"
  else echo "$i FAIL got=[$r]"; fi
done
shift
for h in "$@"; do echo "hidden [$h] -> [$(printf '%b\n' "$h" | timeout 2 "$EXE" | tr -d '\r')]"; done
