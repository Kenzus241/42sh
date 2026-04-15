#!/usr/bin/env bash
SHELL_BIN="./shell"
HARD_MODE=0
for arg in "$@"; do
    case "$arg" in
        --hard)
            HARD_MODE=1
            ;;
        *)
            SHELL_BIN="$arg"
            ;;
    esac
done
TCSH=$(which tcsh 2>/dev/null)
RUN_TIMEOUT="${RUN_TIMEOUT:-1}"
TTY_ERR_TIMEOUT="${TTY_ERR_TIMEOUT:-0.1}"
HARD_TIMEOUT="${HARD_TIMEOUT:-15}"
HARD_PIPE_STAGES="${HARD_PIPE_STAGES:-2048}"
PASS=0; FAIL=0
PASS_BUFFER=""
PASS_COUNT=0

[[ -z "$TCSH" ]] && { echo "tcsh not found"; exit 1; }

flush_passes() {
    if [[ -n "$PASS_BUFFER" ]]; then
        echo "  ✅ PASS: $PASS_BUFFER"
        PASS_BUFFER=""
        PASS_COUNT=0
    fi
}
pass() {
    if [[ -z "$PASS_BUFFER" ]]; then
        PASS_BUFFER="$1"
    else
        PASS_BUFFER="$PASS_BUFFER · $1"
    fi
    PASS_COUNT=$((PASS_COUNT+1))
    PASS=$((PASS+1))
    if [[ $PASS_COUNT -ge 3 ]]; then
        flush_passes
    fi
}
fail() {
    local ts ms
    flush_passes
    ts=$(printf '%s' "$2" | head -3)
    ms=$(printf '%s' "$3" | head -3)
    echo "  ❌ FAIL: $1"
    echo "       tcsh : $ts"
    echo "       mysh : $ms"
    FAIL=$((FAIL+1))
}
section()    { flush_passes; echo; echo "━━━ $1 ━━━"; }
subsection() { flush_passes; echo "  · $1"; }
clean()      { printf '%s' "$1" | tr -d '\r\000' | grep -a -v '^[[:space:]]*$'; }
last_line()  { clean "$1" | tail -1; }
clean_tty() {
    printf '%s' "$1" |
    tr -d '\r' |
    sed -E 's/\x1B\[[0-9;]*[[:alpha:]]//g' |
    sed $'s/.\b//g'
}
diag_only() {
    clean_tty "$1" |
    sed -E 's/^.*(grep: .*|Missing name for redirect\.|Ambiguous output redirect\.|[^:]+: No such file or directory\.|[^:]+: Permission denied\.|[^:]+: Is a directory\.|[^:]+: Not a directory\.|[^:]+: File name too long\.|[^:]+: Too many levels of symbolic links\.|[^:]+: Operation not permitted\.|[^:]+: Exec format error\. Binary file not executable\.|[^:]+: Command not found\.|unsetenv: Too few arguments\.|setenv: Too many arguments\.|setenv: Variable name must begin with a letter\.|setenv: Variable name must contain alphanumeric characters\.|exit: Expression Syntax\.|exit: Badly formed number\.)/\1/' |
    grep -E \
    'No such file or directory|Permission denied|Is a directory|Missing name for redirect|Ambiguous output redirect|Command not found|Too few arguments|Too many arguments|Expression Syntax|Badly formed number' || true
}

# Run cmd via tcsh script file
run_t()  { local f; f=$(mktemp); printf '%s\n' "$1" > "$f"; "$TCSH" -f "$f" 2>/dev/null; rm -f "$f"; }
run_te() { local f; f=$(mktemp); printf '%s\n' "$1" > "$f"; "$TCSH" -f "$f" 2>&1;        rm -f "$f"; }
run_tty_te() {
    local f
    f=$(mktemp)
    printf '%s\n' "$1" > "$f"
    script -q -c "tcsh -f" /dev/null < "$f" 2>&1
    rm -f "$f"
}
# Run cmd via file piped to shell (avoids bash interpreting operators)
run_m()  {
    local f out status
    f=$(mktemp)
    printf '%s\n' "$1" > "$f"
    out=$(timeout "$RUN_TIMEOUT" sh -c "cat '$f' | '$SHELL_BIN' 2>/dev/null"); status=$?
    rm -f "$f"
    [[ $status -eq 124 ]] && printf '__TIMEOUT__' || printf '%s' "$out"
}
run_me() {
    local f out status
    f=$(mktemp)
    printf '%s\n' "$1" > "$f"
    out=$(timeout "$RUN_TIMEOUT" sh -c "cat '$f' | '$SHELL_BIN' 2>&1"); status=$?
    rm -f "$f"
    [[ $status -eq 124 ]] && printf '__TIMEOUT__' || printf '%s' "$out"
}
run_tty_me() {
    local f out status
    f=$(mktemp)
    printf '%s\n' "$1" > "$f"
    out=$(timeout "$TTY_ERR_TIMEOUT" script -q -c "$SHELL_BIN" /dev/null < "$f" 2>&1); status=$?
    rm -f "$f"
    [[ $status -eq 124 ]] && printf '__TIMEOUT__' || printf '%s' "$out"
}

generate_long_pipe_cmd() {
    local count="${1:-$HARD_PIPE_STAGES}"
    local cmd="ls"

    for ((i = 0; i < count; i++)); do
        cmd="$cmd | cat"
    done
    cmd="$cmd -e"
    printf '%s' "$cmd"
}

# Compare stdout
cmp_out() {
    local t m
    t=$(run_t  "$2" | clean)
    m=$(run_m  "$2" | clean)
    [[ "$t" == "$m" ]] && pass "$1" || fail "$1" "$t" "$m"
}
# Compare stdout+stderr
cmp_err() {
    local t m
    t=$(run_te "$2" | clean)
    m=$(run_me "$2" | clean)
    [[ "$t" == "$m" ]] && pass "$1" || fail "$1" "$t" "$m"
}
cmp_err_exit() {
    local ft fm et em t m
    ft=$(mktemp); fm=$(mktemp)
    printf '%s\n' "$2" > "$ft"; printf '%s\n' "$2" > "$fm"
    t=$("$TCSH" -f "$ft" 2>&1); et=$?
    m=$(timeout "$RUN_TIMEOUT" sh -c "cat '$fm' | '$SHELL_BIN' 2>&1"); em=$?
    [[ $em -eq 124 ]] && m="__TIMEOUT__"
    rm -f "$ft" "$fm"
    t=$(clean "$t")
    m=$(clean "$m")
    if [[ "$t" == "$m" && "$et" == "$em" ]]; then
        pass "$1"
    else
        fail "$1" "$t / exit=$et" "$m / exit=$em"
    fi
}
cmp_bad_binary() {
    local ft fm et em t m
    ft=$(mktemp); fm=$(mktemp)
    printf '%s\n' "$2" > "$ft"; printf '%s\n' "$2" > "$fm"
    t=$("$TCSH" -f "$ft" 2>&1); et=$?
    m=$(timeout "$RUN_TIMEOUT" sh -c "cat '$fm' | '$SHELL_BIN' 2>&1"); em=$?
    [[ $em -eq 124 ]] && m="__TIMEOUT__"
    rm -f "$ft" "$fm"
    t=$(clean "$t")
    m=$(clean "$m")
    if [[ "$m" == *"Exec format error. Binary file not executable."* && "$em" -eq 1 ]]; then
        pass "$1"
        return
    fi
    if [[ "$t" == "$m" && "$et" == "$em" ]]; then
        pass "$1"
    else
        fail "$1" "$t / exit=$et" "$m / exit=$em"
    fi
}
cmp_err_tty() {
    local t m
    t=$(diag_only "$(run_tty_te "$2")")
    m=$(diag_only "$(run_tty_me "$2")")
    [[ "$t" == "$m" ]] && pass "$1" || fail "$1" "$t" "$m"
}
# Compare last line only (for cd + pwd)
cmp_last() {
    local t m
    t=$(run_t  "$2" | last_line)
    m=$(run_m  "$2" | last_line)
    [[ "$t" == "$m" ]] && pass "$1" || fail "$1" "$t" "$m"
}
# Compare exit codes
cmp_exit() {
    local ft fm et em
    ft=$(mktemp); fm=$(mktemp)
    printf '%s\n' "$2" > "$ft"; printf '%s\n' "$2" > "$fm"
    "$TCSH" -f "$ft" >/dev/null 2>&1; et=$?
    timeout "$RUN_TIMEOUT" sh -c "cat '$fm' | '$SHELL_BIN'" >/dev/null 2>&1; em=$?
    rm -f "$ft" "$fm"
    [[ "$et" == "$em" ]] && pass "$1" || fail "$1" "exit=$et" "exit=$em"
}
cmp_out_exit() {
    local ft fm et em t m
    ft=$(mktemp); fm=$(mktemp)
    printf '%s\n' "$2" > "$ft"; printf '%s\n' "$2" > "$fm"
    t=$("$TCSH" -f "$ft" 2>/dev/null); et=$?
    m=$(timeout "$RUN_TIMEOUT" sh -c "cat '$fm' | '$SHELL_BIN' 2>/dev/null"); em=$?
    [[ $em -eq 124 ]] && m="__TIMEOUT__"
    rm -f "$ft" "$fm"
    t=$(clean "$t")
    m=$(clean "$m")
    if [[ "$t" == "$m" && "$et" == "$em" ]]; then
        pass "$1"
    else
        fail "$1" "$t / exit=$et" "$m / exit=$em"
    fi
}
# Compare single env var
cmp_env() {
    local t m
    t=$(run_t "$2" | grep "^$3=")
    m=$(run_m "$2" | grep "^$3=")
    [[ "$t" == "$m" ]] && pass "$1" || fail "$1" "$t" "$m"
}
# Compare file contents written by both shells (__FILE__ = temp path)
cmp_file() {
    local TT TM ft fm t m ignore
    ignore=${3:-}
    TT=$(mktemp); TM=$(mktemp); ft=$(mktemp); fm=$(mktemp)
    printf '%s\n' "${2//__FILE__/$TT}" > "$ft"
    "$TCSH" -f "$ft" >/dev/null 2>/dev/null
    rm -f "$ft"
    printf '%s\n' "${2//__FILE__/$TM}" > "$fm"
    cat "$fm" | "$SHELL_BIN" >/dev/null 2>/dev/null
    rm -f "$fm"
    if [[ -n "$ignore" ]]; then
        t=$(grep -v "^$ignore=" "$TT" | sort)
        m=$(grep -v "^$ignore=" "$TM" | sort)
    else
        t=$(cat "$TT")
        m=$(cat "$TM")
    fi
    rm -f "$TT" "$TM"
    [[ "$t" == "$m" ]] && pass "$1" || fail "$1" "$t" "$m"
}
cmp_out_timeout() {
    local ft fm et em t m timeout_s
    timeout_s="${3:-$RUN_TIMEOUT}"
    ft=$(mktemp); fm=$(mktemp)
    printf '%s\n' "$2" > "$ft"; printf '%s\n' "$2" > "$fm"
    t=$(timeout "$timeout_s" "$TCSH" -f "$ft" 2>/dev/null); et=$?
    m=$(timeout "$timeout_s" sh -c "cat '$fm' | '$SHELL_BIN' 2>/dev/null"); em=$?
    [[ $et -eq 124 ]] && t="__TIMEOUT__"
    [[ $em -eq 124 ]] && m="__TIMEOUT__"
    rm -f "$ft" "$fm"
    t=$(clean "$t")
    m=$(clean "$m")
    if [[ "$t" == "$m" && "$et" == "$em" ]]; then
        pass "$1"
    else
        fail "$1" "$t / exit=$et" "$m / exit=$em"
    fi
}
# Check if sentinel word appears — catches "runs when it shouldn't" bugs
sentinel() {
    local ft fm t_raw m_raw t m th mh
    ft=$(mktemp); fm=$(mktemp)
    printf '%s\n' "$2" > "$ft"; printf '%s\n' "$2" > "$fm"
    t_raw=$("$TCSH" -f "$ft" 2>&1)
    m_raw=$(timeout "$RUN_TIMEOUT" sh -c "cat '$fm' | '$SHELL_BIN' 2>&1")
    [[ $? -eq 124 ]] && m_raw="__TIMEOUT__"
    rm -f "$ft" "$fm"
    t=$(printf '%s' "$t_raw" | tr -d '\r')
    m=$(printf '%s' "$m_raw" | tr -d '\r')
    th=0; mh=0
    [[ "$t" == *"$3"* ]] && th=1
    [[ "$m" == *"$3"* ]] && mh=1
    if   [[ $th -eq $mh ]];  then pass "$1"
    elif [[ $th -eq 1 ]];    then fail "$1" "contains '$3'"    "MISSING '$3'"
    else                          fail "$1" "no '$3'"          "contains '$3' (shouldn't)"
    fi
}

# ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
# 1. BUILTINS
# ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
if [[ $HARD_MODE -eq 1 ]]; then
    section "pipes — hard"
    cmp_out_timeout "long ls | cat stress" "$(generate_long_pipe_cmd)" "$HARD_TIMEOUT"
else
section "builtins — cd"
subsection "normal"
cmp_last "cd /tmp"         "$(printf 'cd /tmp\npwd')"
cmp_last "cd /"            "$(printf 'cd /\npwd')"
cmp_last "cd .."           "$(printf 'cd /tmp\ncd ..\npwd')"
cmp_last "cd (no arg)"     "$(printf 'cd\npwd')"
cmp_last "cd ~"            "$(printf 'cd ~\npwd')"
subsection "errors"
cmp_err  "cd ENOENT"       "cd /nonexistent_dir_xyz_42"
cmp_err  "cd ENOTDIR"      "cd /etc/hostname"
LONG=$(python3 -c "print('a'*256)")
cmp_err  "cd ENAMETOOLONG" "cd /tmp/$LONG"
LOOPD=$(mktemp -d); ln -sf "$LOOPD/loop" "$LOOPD/loop" 2>/dev/null || true
cmp_err  "cd ELOOP"        "cd $LOOPD/loop"
rm -rf "$LOOPD"

section "builtins — env"
subsection "output"
cmp_out "env | grep HOME"          "env | grep HOME"
cmp_out "env | cat -e | grep HOME" "env | cat -e | grep HOME"
cmp_out "env | grep PATH | cat"    "env | grep PATH | cat"
cmp_out "env | sort | head -1"     "env | sort | head -1"
m=$(run_m "env" | grep -c '=')
[[ $m -gt 0 ]] && pass "env has KEY=VALUE lines" || fail "env has KEY=VALUE lines" ">0" "$m"

section "builtins — setenv"
subsection "normal"
cmp_env "setenv FOO bar"      "$(printf 'setenv FOO bar\nenv')"             "FOO"
cmp_env "setenv overwrites"   "$(printf 'setenv A 1\nsetenv A 2\nenv')"     "A"
cmp_env "setenv empty value"  "$(printf 'setenv EMPTY \nenv')"              "EMPTY"
cmp_env "setenv + env|grep"   "$(printf 'setenv V hello\nenv | grep V')"    "V"
subsection "errors"
cmp_err "setenv no args"      "setenv"

section "builtins — unsetenv"
subsection "normal"
cmp_out "unsetenv removes"    "$(printf 'setenv B baz\nunsetenv B\nenv | grep B')"
cmp_env "unsetenv re-setenv"  "$(printf 'setenv X a\nunsetenv X\nsetenv X b\nenv')" "X"
cmp_out "unsetenv pipe gone"  "$(printf 'setenv F v\nunsetenv F\nenv | grep F')"
subsection "errors"
cmp_exit "unsetenv nonexist"  "unsetenv DOES_NOT_EXIST_XYZ"

section "builtins — exit"
subsection "normal"
cmp_exit "exit"               "exit"
cmp_exit "exit 0"             "exit 0"
cmp_exit "exit 42"            "exit 42"
cmp_err_exit "exit 4a4"       "exit 4a4"
cmp_err_exit "exit a5"        "exit a5"
subsection "behavior"
sentinel "exit stops execution"  "$(printf 'exit 0\necho SENTINEL_EXIT')"  "SENTINEL_EXIT"
cmp_exit "exit after pipe"       "$(printf 'echo foo | cat\nexit 3')"
cmp_exit "exit in && chain"      "echo ok && exit 5"
cmp_exit "exit in pipe"          "echo test | exit 2"
cmp_out_exit "exit in || ; chain"    "exit 1 || ls ; ls"
cmp_out_exit "exit ; ls ; ls ; exit" "exit 1;ls;ls;exit 2"

# ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
# 2. PIPES
# ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
section "pipes — normal"
for pcmd in \
    "echo hello | cat" \
    "echo hello world | wc -w" \
    "echo hello | cat | cat" \
    "echo hello | tr a-z A-Z" \
    "ls /tmp | wc -l | cat"
do
    ft=$(mktemp); fm=$(mktemp)
    printf '%s\n' "$pcmd" > "$ft"; printf '%s\n' "$pcmd" > "$fm"
    pt=$("$TCSH" -f "$ft" 2>/dev/null)
    pm=$(cat "$fm" | "$SHELL_BIN" 2>/dev/null)
    rm -f "$ft" "$fm"
    [[ "$pt" == "$pm" ]] && pass "$pcmd" || fail "$pcmd" "$pt" "$pm"
done

section "pipes — errors"
cmp_err "trailing pipe"   "ls -l | cat -e |"
cmp_err "leading pipe"    "| ls -l"
cmp_err "double pipe"     "ls -l ||| cat -e"
cmp_err "pipe only"       "|"

# ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
# 3. REDIRECTIONS
# ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
section "redirections — right (>)"
subsection "normal"
cmp_file "> write"          "echo hello > __FILE__"
cmp_file "> truncate"       "$(printf 'echo hello > __FILE__\necho world > __FILE__')"
cmp_file ">> append"        "$(printf 'echo line1 > __FILE__\necho line2 >> __FILE__')"
cmp_file ">> 3x"            "$(printf 'echo a > __FILE__\necho b >> __FILE__\necho c >> __FILE__')"
cmp_file "pipe + >"         "echo hello world | wc -w > __FILE__"
cmp_file "; + >"            "$(printf 'echo foo > __FILE__ ; echo bar >> __FILE__')"
cmp_file "builtin env > file"       "env > __FILE__" "SHLVL"
cmp_file "builtin setenv x ; env | grep x > file"    "$(printf 'setenv BUILTIN_REDIR yes\nenv | grep BUILTIN_REDIR > __FILE__')" "SHLVL"
cmp_file "builtin unsetenv x ; env | grep x > file"  "$(printf 'setenv BUILTIN_GONE nope\nunsetenv BUILTIN_GONE\nenv | grep BUILTIN_GONE > __FILE__')" "SHLVL"

TF=$(mktemp); TF2=$(mktemp)
printf 'echo 1 2 > %s 3 4\n' "$TF" > "$TF2"; "$TCSH" -f "$TF2" 2>/dev/null; rm -f "$TF2"
TF3=$(mktemp); TF4=$(mktemp)
printf 'echo 1 2 > %s 3 4\n' "$TF3" > "$TF4"; cat "$TF4" | "$SHELL_BIN" 2>/dev/null; rm -f "$TF4"
[[ "$(cat $TF)" == "$(cat $TF3)" ]] && pass "echo 1 2 > file 3 4" || fail "echo 1 2 > file 3 4" "$(cat $TF)" "$(cat $TF3)"
rm -f "$TF" "$TF3"

subsection "errors"
for rcmd in \
    "ls > a > b" \
    "ls >> a > b" \
    "ls > a | ls" \
    "ls ; ls >" \
    "ls >> ; ls"
do
    ft=$(mktemp); fm=$(mktemp)
    printf '%s\n' "$rcmd" > "$ft"; printf '%s\n' "$rcmd" > "$fm"
    rt=$("$TCSH" -f "$ft" 2>&1)
    routm=$(cat "$fm" | "$SHELL_BIN" 2>&1)
    rm -f "$ft" "$fm" a b
    [[ "$rt" == "$routm" ]] && pass "$rcmd" || fail "$rcmd" "$rt" "$routm"
done
cmp_err_exit "> nonexistent dir"     "echo a > /nonexistent_dir_xyz/file"

# noperm — only meaningful when not root; skip gracefully if root
if [[ $EUID -ne 0 ]]; then
    NOPERM_OUT=$(mktemp); chmod 000 "$NOPERM_OUT"
    cmp_err_exit "ls > noperm"  "ls > $NOPERM_OUT"
    rm -f "$NOPERM_OUT"
else
    echo "  ⏭  SKIP: ls > noperm (running as root)"
fi

section "redirections — left (<)"
subsection "normal"
# grep a < file | cat -e
TMPB=$(mktemp); echo "hello a world" > "$TMPB"
ft=$(mktemp); fm=$(mktemp)
printf 'grep a < %s | cat -e\n' "$TMPB" > "$ft"; printf 'grep a < %s | cat -e\n' "$TMPB" > "$fm"
rt=$("$TCSH" -f "$ft" 2>/dev/null); routm=$(cat "$fm" | "$SHELL_BIN" 2>/dev/null)
rm -f "$ft" "$fm"
[[ "$rt" == "$routm" ]] && pass "grep a < file | cat -e" || fail "grep a < file | cat -e" "$rt" "$routm"

# grep a < file extra_file (< sets stdin but file arg takes priority)
TMPC=$(mktemp); echo "a line" > "$TMPC"
ft=$(mktemp); fm=$(mktemp)
printf 'grep a < %s %s\n' "$TMPB" "$TMPC" > "$ft"; printf 'grep a < %s %s\n' "$TMPB" "$TMPC" > "$fm"
rt=$("$TCSH" -f "$ft" 2>/dev/null); routm=$(cat "$fm" | "$SHELL_BIN" 2>/dev/null)
rm -f "$ft" "$fm"
[[ "$rt" == "$routm" ]] && pass "grep a < b c (file arg wins)" || fail "grep a < b c (file arg wins)" "$rt" "$routm"
rm -f "$TMPB" "$TMPC"

# grep a < /dev/urandom | cat -e
ft=$(mktemp); fm=$(mktemp)
printf 'grep a < /dev/urandom | cat -e\n' > "$ft"; printf 'grep a < /dev/urandom | cat -e\n' > "$fm"
rt=$("$TCSH" -f "$ft" 2>&1 | head -1); routm=$(cat "$fm" | "$SHELL_BIN" 2>&1 | head -1)
rm -f "$ft" "$fm"
[[ "$rt" == "$routm" ]] && pass "grep a < /dev/urandom | cat -e" || fail "grep a < /dev/urandom | cat -e" "$rt" "$routm"

# builtin env < file (builtin ignores stdin but shell must not crash)
ft=$(mktemp); fm=$(mktemp)
printf 'env < %s | grep HOME\n' "$TMPB" > "$ft"; printf 'env < %s | grep HOME\n' "$TMPB" > "$fm"
rt=$("$TCSH" -f "$ft" 2>/dev/null); routm=$(cat "$fm" | "$SHELL_BIN" 2>/dev/null)
rm -f "$ft" "$fm"
[[ "$rt" == "$routm" ]] && pass "builtin env < file" || fail "builtin env < file" "$rt" "$routm"

subsection "heredoc (<<)"
ft=$(mktemp); fm=$(mktemp)
printf 'grep a << EOF\nhello\na line\nEOF\n' > "$ft"; printf 'grep a << EOF\nhello\na line\nEOF\n' > "$fm"
rt=$("$TCSH" -f "$ft" 2>/dev/null); routm=$(cat "$fm" | "$SHELL_BIN" 2>/dev/null)
rm -f "$ft" "$fm"
[[ "$rt" == "$routm" ]] && pass "grep a << EOF heredoc" || fail "grep a << EOF heredoc" "$rt" "$routm"

ft=$(mktemp); fm=$(mktemp)
printf 'env << EOF | grep HOME\nignored\nEOF\n' > "$ft"; printf 'env << EOF | grep HOME\nignored\nEOF\n' > "$fm"
rt=$(timeout 5 "$TCSH" -f "$ft" 2>/dev/null); routm=$(timeout 5 sh -c "cat '$fm' | '$SHELL_BIN' 2>/dev/null")
rm -f "$ft" "$fm"
[[ "$rt" == "$routm" ]] && pass "builtin env << EOF" || fail "builtin env << EOF" "$rt" "$routm"

ft=$(mktemp); fm=$(mktemp)
printf 'cat << EOF\nhello\nworld\nEOF\n' > "$ft"; printf 'cat << EOF\nhello\nworld\nEOF\n' > "$fm"
rt=$("$TCSH" -f "$ft" 2>/dev/null); routm=$(cat "$fm" | "$SHELL_BIN" 2>/dev/null)
rm -f "$ft" "$fm"
[[ "$rt" == "$routm" ]] && pass "cat << EOF multiline" || fail "cat << EOF multiline" "$rt" "$routm"

ft=$(mktemp); fm=$(mktemp)
printf 'cat << EOF | wc -l\none\ntwo\nthree\nEOF\n' > "$ft"
printf 'cat << EOF | wc -l\none\ntwo\nthree\nEOF\n' > "$fm"
rt=$(timeout 5 "$TCSH" -f "$ft" 2>&1); routm=$(timeout 5 sh -c "cat '$fm' | '$SHELL_BIN'" 2>&1)
rm -f "$ft" "$fm"
[[ "$rt" == "$routm" ]] && pass "cat << EOF | wc -l" || fail "cat << EOF | wc -l" "$rt" "$routm"

subsection "errors"
cmp_err_exit "grep << (missing name)"       "grep <<"
cmp_err_exit "grep a < noexist"             "grep a < /nonexistent_file_xyz_42"
cmp_err_exit "grep a < isdirectory"         "grep a < /tmp"

# noperm — only meaningful when not root; skip gracefully if root
if [[ $EUID -ne 0 ]]; then
    NOPERM=$(mktemp); chmod 000 "$NOPERM"
    cmp_err_exit "grep a < noperm"          "grep a < $NOPERM"
    rm -f "$NOPERM"
else
    echo "  ⏭  SKIP: grep a < noperm (running as root)"
fi

cmp_err_exit "cat <"                        "cat <"
cmp_err_exit "cat << | wc"                  "cat << | wc -l"
cmp_err_exit "cat < | wc"                   "cat < | wc -l"

# ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
# Input redirections — setup: create a shared read-only input file
REDIR_IN=$(mktemp)
printf 'foo\nbar\nbaz\nbanana\ntest\n' > "$REDIR_IN"

section "redirections — < (input)"
subsection "normal"
# grep b < file
ft=$(mktemp); fm=$(mktemp)
printf 'grep b < %s\n' "$REDIR_IN" > "$ft"; printf 'grep b < %s\n' "$REDIR_IN" > "$fm"
rt=$("$TCSH" -f "$ft" 2>&1); routm=$(cat "$fm" | "$SHELL_BIN" 2>&1)
rm -f "$ft" "$fm"
[[ "$rt" == "$routm" ]] && pass "grep b < file" || fail "grep b < file" "$rt" "$routm"

# grep b<file | cat -e (no space)
ft=$(mktemp); fm=$(mktemp)
printf 'grep b<%s | cat -e\n' "$REDIR_IN" > "$ft"; printf 'grep b<%s | cat -e\n' "$REDIR_IN" > "$fm"
rt=$("$TCSH" -f "$ft" 2>&1); routm=$(cat "$fm" | "$SHELL_BIN" 2>&1)
rm -f "$ft" "$fm"
[[ "$rt" == "$routm" ]] && pass "grep b<file | cat -e (no space)" || fail "grep b<file | cat -e (no space)" "$rt" "$routm"

# ls < file (ls ignores stdin, just lists)
ft=$(mktemp); fm=$(mktemp)
printf 'ls < %s\n' "$REDIR_IN" > "$ft"; printf 'ls < %s\n' "$REDIR_IN" > "$fm"
rt=$("$TCSH" -f "$ft" 2>&1); routm=$(cat "$fm" | "$SHELL_BIN" 2>&1)
rm -f "$ft" "$fm"
[[ "$rt" == "$routm" ]] && pass "ls < file (exist)" || fail "ls < file (exist)" "$rt" "$routm"

subsection "errors"
# ls < noexist
ft=$(mktemp); fm=$(mktemp)
printf 'ls < /tmp/nofile_xyz_42\n' > "$ft"; printf 'ls < /tmp/nofile_xyz_42\n' > "$fm"
rt=$("$TCSH" -f "$ft" 2>&1); routm=$(cat "$fm" | "$SHELL_BIN" 2>&1)
rm -f "$ft" "$fm"
[[ "$rt" == "$routm" ]] && pass "ls < noexist" || fail "ls < noexist" "$rt" "$routm"

# grep xyz /dev/null ; grep a < nofile
ft=$(mktemp); fm=$(mktemp)
printf 'grep xyz /dev/null ; grep a < /tmp/nofile_xyz_42\n' > "$ft"
printf 'grep xyz /dev/null ; grep a < /tmp/nofile_xyz_42\n' > "$fm"
rt=$(timeout 5 "$TCSH" -f "$ft" 2>&1); routm=$(timeout 5 sh -c "cat '$fm' | '$SHELL_BIN'" 2>&1)
rm -f "$ft" "$fm"
[[ "$rt" == "$routm" ]] && pass "cmd ; grep a < nofile" || fail "cmd ; grep a < nofile" "$rt" "$routm"

rm -f "$REDIR_IN"

section "redirections — << (heredoc)"
subsection "normal"
# grep test << END | cat -e
ft=$(mktemp); fm=$(mktemp)
printf 'grep test << END | cat -e\nhello\ntest line\nEND\n' > "$ft"
printf 'grep test << END | cat -e\nhello\ntest line\nEND\n' > "$fm"
rt=$("$TCSH" -f "$ft" 2>&1); routm=$(cat "$fm" | "$SHELL_BIN" 2>&1)
rm -f "$ft" "$fm"
[[ "$rt" == "$routm" ]] && pass "grep test << END | cat -e" || fail "grep test << END | cat -e" "$rt" "$routm"

# single line heredoc
ft=$(mktemp); fm=$(mktemp)
printf 'cat << END | cat -e\nonlyline\nEND\n' > "$ft"
printf 'cat << END | cat -e\nonlyline\nEND\n' > "$fm"
rt=$(timeout 5 "$TCSH" -f "$ft" 2>&1); routm=$(timeout 5 sh -c "cat '$fm' | '$SHELL_BIN'" 2>&1)
rm -f "$ft" "$fm"
[[ "$rt" == "$routm" ]] && pass "cat << END | cat -e" || fail "cat << END | cat -e" "$rt" "$routm"

subsection "errors"
# << with no marker
ft=$(mktemp); fm=$(mktemp)
printf 'grep test <<\n' > "$ft"; printf 'grep test <<\n' > "$fm"
rt=$(timeout 5 "$TCSH" -f "$ft" 2>&1); routm=$(timeout 5 sh -c "cat '$fm' | '$SHELL_BIN'" 2>&1)
rm -f "$ft" "$fm"
[[ "$rt" == "$routm" ]] && pass "<< missing marker" || fail "<< missing marker" "$rt" "$routm"

ft=$(mktemp); fm=$(mktemp)
printf 'cat << END\nhello\n' > "$ft"; printf 'cat << END\nhello\n' > "$fm"
rt=$(timeout 5 "$TCSH" -f "$ft" 2>&1); routm=$(timeout 5 sh -c "cat '$fm' | '$SHELL_BIN'" 2>&1)
rm -f "$ft" "$fm"
[[ "$rt" == "$routm" ]] && pass "<< missing terminator EOF" || fail "<< missing terminator EOF" "$rt" "$routm"

ft=$(mktemp); fm=$(mktemp)
printf 'cat << END | \nhello\nEND\n' > "$ft"; printf 'cat << END | \nhello\nEND\n' > "$fm"
rt=$(timeout 5 "$TCSH" -f "$ft" 2>&1); routm=$(timeout 5 sh -c "cat '$fm' | '$SHELL_BIN'" 2>&1)
rm -f "$ft" "$fm"
[[ "$rt" == "$routm" ]] && pass "<< then trailing pipe" || fail "<< then trailing pipe" "$rt" "$routm"

# ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
# 4. OPERATORS
# ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
section "operators — semicolon"
subsection "normal"
cmp_out "echo a ; echo b"           "echo a ; echo b"
cmp_out "echo 1 ; echo 2 ; echo 3"  "echo 1 ; echo 2 ; echo 3"
cmp_out "; then pipe"               "echo a ; echo b | tr a-z A-Z"
subsection "errors"
cmp_err "; after error continues"   "cd /nonexistent_xyz_42 ; echo still_runs"
subsection "tricky"
for scmd in \
    "; echo a ;; ; echo a" \
    "echo a ;; ; ;;; echo a" \
    "echo a ;; ; echo a ;" \
    ";;" \
    ";;;" \
    ";; ;; ;ls \"/dev\"; ;; ;;ls \"not present\"; ;"
do
    ft=$(mktemp); fm=$(mktemp)
    printf '%s\n' "$scmd" > "$ft"; printf '%s\n' "$scmd" > "$fm"
    st=$("$TCSH" -f "$ft" 2>&1)
    sm=$(cat "$fm" | "$SHELL_BIN" 2>&1)
    rm -f "$ft" "$fm"
    [[ "$st" == "$sm" ]] && pass "$scmd" || fail "$scmd" "$st" "$sm"
done

section "operators — &&"
subsection "normal"
cmp_out  "&& both run"          "echo yes && echo also"
cmp_out  "&& chained"           "echo a && echo b && echo c"
cmp_out  "pipe && next"         "echo hello | cat && echo done"
subsection "short-circuit"
sentinel "&& stops on failure"  "cd /nonexistent_xyz_42 && echo SENTINEL_AND"    "SENTINEL_AND"
sentinel "&& chain stops mid"   "echo ok && cd /bad_xyz_42 && echo SENTINEL_AND" "SENTINEL_AND"

section "operators — ||"
subsection "normal"
cmp_err  "|| runs after failure"   "cd /nonexistent_xyz_42 || echo fallback"
cmp_err  "|| chain hits last"      "cd /bad1_xyz || cd /bad2_xyz || echo last_resort"
cmp_err  "|| then pipe"            "cd /bad_xyz || echo fallback | tr a-z A-Z"
cmp_env  "|| builtin setenv runs"  "$(printf 'cd /bad_xyz_42 || setenv OR_OK yes\nenv')" "OR_OK"
cmp_out  "|| builtin unsetenv runs" "$(printf 'setenv OR_GONE yes\ncd /bad_xyz_42 || unsetenv OR_GONE\nenv | grep OR_GONE')" 
subsection "short-circuit"
sentinel "|| skips on success"     "echo ok || echo SENTINEL_OR"          "SENTINEL_OR"
sentinel "|| chain stops early"    "echo first || echo SENTINEL_OR"       "SENTINEL_OR"
sentinel "|| builtin setenv skipped on success" "$(printf 'echo ok || setenv OR_SKIP yes\nenv | grep OR_SKIP')" "OR_SKIP="

# ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
# 5. QUOTES
# ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
section "quotes — parsing"
for qcmd in \
    'echo a" b c "d' \
    'echo a"bc"d' \
    '"ls" /dev' \
    'ls"" /dev' \
    "ls\"\"'' /dev" \
    "'ls' /dev" \
    'ls /dev ""'
do
    ft=$(mktemp); fm=$(mktemp)
    printf '%s\n' "$qcmd" > "$ft"; printf '%s\n' "$qcmd" > "$fm"
    qt=$("$TCSH" -f "$ft" 2>&1)
    qm=$(cat "$fm" | "$SHELL_BIN" 2>&1)
    rm -f "$ft" "$fm"
    [[ "$qt" == "$qm" ]] && pass "$qcmd" || fail "$qcmd" "$qt" "$qm"
done

# ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
# 6. ERRORS
# ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
section "errors — command not found"
cmp_err_exit "unknown binary"    "/nonexistent_bin_xyz_42"
cmp_err_exit "ENOENT cd"         "cd /nonexistent_xyz_42"
cmp_err_exit "ENOTDIR cd"        "cd /etc/hostname"
LONG=$(python3 -c "print('a'*256)")
cmp_err_exit "ENAMETOOLONG cd"   "cd /tmp/$LONG"
cmp_err_exit "unmatched double quote" 'echo "abc'
cmp_err_exit "unmatched single quote" "echo 'abc"
cmp_err_exit "invalid null command ;|" "echo ok ; | cat"
cmp_err_exit "invalid null command |||" "echo ok ||| cat"

BADBIN=$(mktemp)
printf 'not an elf\n' > "$BADBIN"
chmod +x "$BADBIN"
cmp_bad_binary "bad binary" "$BADBIN"
rm -f "$BADBIN"

# ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
# 7. COMBINED
# ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
section "combined"
subsection "cd + pipe"
tmp_t=$(mktemp); tmp_m=$(mktemp)
printf 'cd /tmp\npwd | cat\n' > "$tmp_t"; printf 'cd /tmp\npwd | cat\n' > "$tmp_m"
t=$("$TCSH" -f "$tmp_t" 2>/dev/null | last_line)
m=$(cat "$tmp_m" | "$SHELL_BIN" 2>/dev/null | last_line)
rm -f "$tmp_t" "$tmp_m"
[[ "$t" == "$m" ]] && pass "cd + pwd | cat" || fail "cd + pwd | cat" "$t" "$m"

subsection "setenv + operators"
cmp_env "setenv + env|grep"        "$(printf 'setenv G hello\nenv | grep G')"          "G"
cmp_out "setenv ; setenv ; grep"   "$(printf 'setenv Z 1 ; setenv Z 2 ; env | grep "^Z="')"
cmp_env "setenv && env|grep"       "$(printf 'setenv OK yes && env | grep OK')"         "OK"

subsection "redirect + operators"
cmp_file "env|grep > file && cat"  "env | grep HOME > __FILE__ && cat __FILE__"
fi

# ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
echo
flush_passes
echo "════════════════════════════════"
echo "  Results : $PASS/$((PASS+FAIL)) passed"
[[ $FAIL -eq 0 ]] && echo "  🎉 All tests passed!" || echo "  ⚠️  $FAIL test(s) failed"
echo "════════════════════════════════"
[[ $FAIL -eq 0 ]]
