#!/bin/bash
# $1=seed $2=name $3..=env assignments ; writes one line "seed T E time refSkip" to stdout
S=/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/planknob
B=${BIN:-$S/yn}
sd=$1; shift; nm=$1; shift
PL=${PLTL:-1e4}
r=$(env AHC_LOCAL=1 AHC_DCACHE=/tmp/claude-1000/-home-berry-Atc/61ca84e6-abf8-46a7-b10a-503e7be1effc/scratchpad/pnu/dc AHC_PLANTL=$PL AHC_TL=${TLV:-1e5} "$@" $B < /home/berry/Atc/ahc074/in_big/in/$sd.txt 2>&1 >/dev/null)
e=$(echo "$r" | grep -o '^E=[0-9]* T=[0-9]*' | sed 's/E=//;s/T=//')
t=$(echo "$r" | grep -o ' time=[0-9.]*' | tail -1 | sed 's/ time=//')
rs=$(echo "$r" | grep -o 'refSkipOrders=[0-9]*' | sed 's/.*=//')
fb=$(echo "$r" | grep -o 'fbTrig=[0-9]*' | sed 's/.*=//')
vi=$(echo "$r" | grep -o 'verInvis=[0-9]* verWrong=[0-9]* verOrd=[0-9]*' | sed 's/[a-zA-Z]*=//g')
echo "$sd $e $t $rs $fb $vi"
