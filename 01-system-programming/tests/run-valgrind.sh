apk add --no-cache gcc musl-dev valgrind >/dev/null
cd /src/tests
mkdir -p /tmp/vg
for t in stress-dynamic-arr:-DAPPEND_COUNT=200000u stress-pop:-DOPS=200000u stress-shrink: stress-oom: stress-init-oom: stress-zero:; do
    name=${t%%:*}; flags=${t#*:}
    gcc -g -O0 $flags $name.c -o /tmp/vg/$name 2>/dev/null
    echo "=== $name"
    valgrind --leak-check=full --error-exitcode=9 /tmp/vg/$name > /tmp/vg/$name.out 2>&1
    echo "exit code: $?"
    grep -E "ERROR SUMMARY|All heap blocks|definitely lost:|Invalid" /tmp/vg/$name.out
done
