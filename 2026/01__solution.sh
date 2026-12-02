#!/usr/bin/env bash

# pure bash solution for https://adventofcode.com/2026/day/1

err() {
	printf '%s\n' "$*" >&2
	exit 1
}

calc_least() {
	declare -i i=0 new_id=0 c=0 old_c=0 top_c=$MAX_C top_id=0
	declare -i old_id=${ID_ARR[0]} len=${#ID_ARR[@]}
	for ((i=0; i<=${#ID_ARR[@]}; i++)) ; do
		# skip if we match previous winners
		if [[ "${ID_ARR[i]}" ]] \
		&& ((${ID_ARR[i]} == ${ST:-0} \
		|| ${ID_ARR[i]} == ${ND:-0} \
		|| ${ID_ARR[i]} == ${RD:-0} )) ; then
			continue
		fi
		# we have new array index to process
		new_id=${ID_ARR[i]}
		# if we match the last index, add to the counter
		if ((new_id == old_id)) ; then
			((c++))
			old_c=$c
			# if we are still counting, update old id
			# and skip the rest, as we only care about
			# comparing the final count for each id
			old_id=${ID_ARR[i]}
			continue
		# if we do not match the last index, we're on
		# count 1 of the next id
		else
			# record prev count
			old_c=$c
			# reset count
			c=1
		fi
		# if the final count is less than the previous
		# one, we record it
		if ((old_c<top_c)) ; then
			top_id=$old_id
			top_c=$old_c
		fi
		# update old id
		old_id=${ID_ARR[i]}
	done
	case "$1" in
		1) ST=$top_id ; ST_C=$top_c ;;
		2) ND=$top_id ; ND_C=$top_c ;;
		3) RD=$top_id ; RD_C=$top_c ;;
	esac
}

calc_most() {
	declare -i i=0 new_id=0 c=0 old_c=0 top_c=0 top_id=0
	declare -i old_id=${ID_ARR[0]} len=${#ID_ARR[@]}
	for ((i=0; i<=${#ID_ARR[@]}; i++)) ; do
		# skip if we match previous winners
		if [[ "${ID_ARR[i]}" ]] \
		&& ((${ID_ARR[i]} == ${ST:-0} \
		|| ${ID_ARR[i]} == ${ND:-0} \
		|| ${ID_ARR[i]} == ${RD:-0} )) ; then
			continue
		fi
		# we have new array index to process
		new_id=${ID_ARR[i]}
		# if we match the last index, add to the counter
		if ((new_id == old_id)) ; then
			((c++))
			# record new count
			old_c=$c
		# if we do not match the last index, we're on
		# count 1 of the next id
		else
			# record prev count
			old_c=$c
			# reset count
			c=1
		fi
		# if the count is greater than / equal to the highest
		# count, we record a new highest value
		if ((old_c>top_c)) ; then
			top_id=$old_id
			top_c=$c
		fi
		# update old id
		old_id=${ID_ARR[i]}
	done
	case "$1" in
		1) ST=$top_id ; ST_C=$top_c ;;
		2) ND=$top_id ; ND_C=$top_c ;;
		3) RD=$top_id ; RD_C=$top_c ;;
	esac
}

# get container IDs as int array from file
declare -ai ID_ARR
readarray -t ID_ARR < "$1"

# sort array
enable asort 2>/dev/null || err "Unable to enable asort builtin"
asort ID_ARR || err "Unable to sort array with asort"

# 3 most common
calc_most 1
calc_most 2
calc_most 3
printf 'Most common Container IDs:\n'
printf '  1st: %d: ×%d\n' "$ST" "$ST_C"
printf '  2nd: %d: ×%d\n' "$ND" "$ND_C"
printf '  3rd: %d: ×%d\n' "$RD" "$RD_C"
printf 'Final result: %d×%d×%d=%d\n' "$ST" "$ND" "$RD" $((ST * ND * RD))
declare -i MAX_C=$ST
unset ST ND RD ST_C ND_C RD_C

# 3 rarest
calc_least 1
calc_least 2
calc_least 3
printf 'Least common Container IDs:\n'
printf '  1st: %d: ×%d\n' "$ST" "$ST_C"
printf '  2nd: %d: ×%d\n' "$ND" "$ND_C"
printf '  3rd: %d: ×%d\n' "$RD" "$RD_C"
printf 'Final result: %d×%d×%d=%d\n' "$ST" "$ND" "$RD" $((ST * ND * RD))
