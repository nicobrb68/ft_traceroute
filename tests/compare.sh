#!/bin/bash
# Compare ft_traceroute with the system traceroute (Butskoy 2.1.6).
# Run it from the repository: ./tests/compare.sh [path of the reference traceroute]
# For now only the command line is compared: stderr, exit code and the first
# line of stdout (the tracing itself comes later).

REF=${1:-traceroute}
FT=./ft_traceroute
OK=0
KO=0

# The usage line shows argv[0]: replace it by PROG
normalize()
{
	sed -E -e 's#^  [^ ]*traceroute \[#  PROG [#'
}

# run_one PROG ARGS...: stderr, then the first line of stdout, then the exit code
run_one()
{
	local prog=$1
	shift
	timeout 30 "$prog" "$@" > /tmp/cmp_out 2> /tmp/cmp_err
	local code=$?
	cat /tmp/cmp_err
	echo "--- stdout:"
	head -1 /tmp/cmp_out
	echo "exit $code"
}

# run_case ARGS...: run both programs, compare
run_case()
{
	run_one "$REF" "$@" | normalize > /tmp/cmp_ref
	run_one "$FT" "$@" | normalize > /tmp/cmp_ft
	if diff /tmp/cmp_ref /tmp/cmp_ft > /tmp/cmp_diff; then
		echo "OK  $*"
		OK=$((OK + 1))
	else
		echo "KO  $*   (< traceroute, > ft_traceroute)"
		sed 's/^/      /' /tmp/cmp_diff
		KO=$((KO + 1))
	fi
}

make -s || exit 1
echo "Reference: $REF"

# help and missing arguments
run_case
run_case --help
run_case --help 127.0.0.1
run_case 127.0.0.1 --help
run_case --
run_case --help=3
run_case --he
run_case --nope --help
run_case -Y --help

# bad options
run_case -Y 127.0.0.1
run_case -h
run_case --=3 127.0.0.1
run_case 127.0.0.1 -5
run_case 127.0.0.1 1 2 -Y

# host
run_case 127.0.0.1
# not "localhost": the reference picks its IPv6 address (::1), we are IPv4 only (subject)
run_case -- 127.0.0.1
run_case nope.invalid
run_case 999.1.1.1
run_case ""
run_case -
run_case nope.invalid abc
run_case nope.invalid 1 2

# packetlen
for n in 0 27 28 29 100 0x40 0100 +5 " 5" 65000 65001 70000 2147483648 4294967296 \
	4294967356 abc 12abc 1e3 "" -; do
	run_case 127.0.0.1 "$n"
done
run_case 127.0.0.1 abc 70000

echo
echo "$OK OK, $KO KO"
