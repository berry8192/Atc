#!/bin/bash
# 1 行 1 つの lev.sh の引数を順に回す: queue.sh <file>
W=/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designw2
cd $W
while read -r line; do
  [ -z "$line" ] && continue
  case "$line" in \#*) continue;; esac
  ./lev.sh $line > /dev/null 2>&1
done < $1
echo "$(date +%H:%M) queue $1 done" >> $W/lev.log
