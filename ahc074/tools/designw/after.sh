#!/bin/bash
# after.sh <前の queue のファイル名> <次の queue のファイル名>: 前の queue の終わりを lev.log で待ってから次を回す
W=/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designw
until grep -q "queue $1 done" $W/lev.log; do sleep 10; done
$W/queue.sh $2
