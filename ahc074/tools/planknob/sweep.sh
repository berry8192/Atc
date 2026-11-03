#!/bin/bash
# usage: sweep.sh name [ENV=val ...]   -> res/name.txt (seed E T time refSkip fbTrig)
S=/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/planknob
nm=$1; shift
N=${NSEED:-300}; P=${PAR:-9}
[ -s $S/res/$nm.txt ] && [ $(wc -l < $S/res/$nm.txt) -ge $N ] && { echo "skip $nm"; exit 0; }
seq -f "%04g" 0 $((N-1)) | xargs -P $P -I{} $S/one.sh {} $nm "$@" | sort > $S/res/$nm.txt
echo "done $nm $(wc -l < $S/res/$nm.txt)"
