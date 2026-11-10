#!/bin/bash
# afterline.sh <lev.log の行の一部> <queue file>: その行が出るのを待ってから queue を回す
W=/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/designw
until grep -q "$1" $W/lev.log; do sleep 5; done
$W/queue.sh $2
