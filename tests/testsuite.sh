!/bin/sh
#set -x

RED="\e[31m"
GREEN="\e[32m"
YELLOW="\e[33m"
BLUE="\e[34m"
TURQUOISE="\e[36m"
WHITE="\e[0m"

TOTAL_RUN=0
TOTAL_FAIL=0
TOTAL_BON=0

ref_file_out=/tmp/.ref_file_out
ref_file_err=/tmp/.ref_file_err

my_file_out=/tmp/.my_file_out
my_file_err=/tmp/.my_file_err

run_test()
{
    [ -e "$1" ] || echo "Missing test file $1" 1>&2
    success=true
    TOTAL_RUN=$((TOTAL_RUN+1))

    REF_CODE=$1
    shift
    ./../src/tc -X --parse $@
    MY_CODE=$?

    if [ $REF_CODE -ne $MY_CODE ]; then
        echo -ne "test : $@: $RED RETURN$WHITE - pas le meme code de retour.\n
        Retour = $MY_CODE alors que expected $REF_CODE C NIL\n\n"
        TOTAL_FAIL=$((TOTAL_FAIL+1))
        success=false
    else
        echo -e "test: $@: $GREEN OK$WHITE\n"
        TOTAL_BON=$((TOTAL_BON+1))
    fi
}

run_test_bind()
{
    [ -e "$1" ] || echo "Missing test file $1" 1>&2
    success=true
    TOTAL_RUN=$((TOTAL_RUN+1))

    REF_CODE=$1
    shift
    ./../src/tc -bB $@
    MY_CODE=$?

    if [ $REF_CODE -ne $MY_CODE ]; then
        echo -ne "test : $@: $RED RETURN$WHITE - pas le meme code de retour.\n
        Retour = $MY_CODE alors que expected $REF_CODE C NIL\n\n"
        TOTAL_FAIL=$((TOTAL_FAIL+1))
        success=false
    else
        echo -e "test: $@: $GREEN OK$WHITE\n"
        TOTAL_BON=$((TOTAL_BON+1))
    fi
}

run_test_type()
{
    [ -e "$1" ] || echo "Missing test file $1" 1>&2
    success=true
    TOTAL_RUN=$((TOTAL_RUN+1))

    REF_CODE=$1
    shift
    ./../src/tc -T $@
    MY_CODE=$?

    if [ $REF_CODE -ne $MY_CODE ]; then
        echo -ne "test : $@: $RED RETURN$WHITE - pas le meme code de retour.\n
        Retour = $MY_CODE alors que expected $REF_CODE C NIL\n\n"
        TOTAL_FAIL=$((TOTAL_FAIL+1))
        success=false
    else
        echo -e "test: $@: $GREEN OK$WHITE\n"
        TOTAL_BON=$((TOTAL_BON+1))
    fi
}

echo -e "$BLUE #################################################################"
echo -e "$WHITE ############## TEST GOOD ######################################"
echo -e "$BLUE ################################################################# $WHITE\n\n"
for FILE in good/*
do
    run_test 0 $FILE
    run_test_bind 0 $FILE
    run_test_type 0 $FILE
done

echo -e "$BLUE #################################################################"
echo -e "$WHITE ############## SYNTAX ERROR ###################################"
echo -e "$BLUE ################################################################# $WHITE\n\n"
for FILE in syntax/*
do
    run_test 2 $FILE
done

echo -e "$BLUE #################################################################"
echo -e "$WHITE ############## TYPE ERROR ###################################"
echo -e "$BLUE ################################################################# $WHITE\n\n"
for FILE in typeE/*
do
    run_test_type 5 $FILE
done

echo -e "$BLUE #################################################################"
echo -e "$WHITE ############## BIND ERROR ###################################"
echo -e "$BLUE ################################################################# $WHITE\n\n"
for FILE in bind/*
do
    run_test_bind 4 $FILE
done

PERCENT_SUCCES=$(((TOTAL_RUN - TOTAL_FAIL) * 100 / TOTAL_RUN))
echo -e "$BLUE==========================="
echo -e "$WHITE RECAP: $([ $PERCENT_SUCCES -eq 100 ] && echo $GREEN || echo $RED) $PERCENT_SUCCES%"

if [ $PERCENT_SUCCES -ne 100 ]; then
    echo -e "$WHITE NB FAILS: $RED $TOTAL_FAIL"
    echo -e "$WHITE NB PASS: $GREEN $TOTAL_BON"
    if [ $PERCENT_SUCCES -eq 0 ]; then
        echo -e "$TURQUOISE $MDM 0"
    elif [ $PERCENT_SUCCES -gt 80 ]; then
        echo -e "$GREEN C carre l'EKIP!"
    elif [ $PERCENT_SUCCES -gt 50 ]; then
        echo -e "$YELLOW PRESQUE persevere!"
    elif [ $PERCENT_SUCCES -gt 30 ]; then
        echo -e "$YELLOW Force a toi chef !"
        echo -e "                   .--.  .-'''-.  .--.        "
        echo -e "                  /."".v'.-. .-.'v.""\\                 "
        echo -e "                 ||  / / O| | O\ \  ||                 "
        echo -e "                  \\_/| \__| |__/ |\_//                 "
        echo -e "                  \`-'\  .-n-n-.  /\`-'                  "
        echo -e "                   _.-\/       \/-._                   "
        echo -e "                 .'   (\\\`.___.'/)   \`.                 "
        echo -e "                /      \\\`.___.'/      \`.               "
        echo -e "               /        \`.___.'         \              "
        echo -e "               |     |             \     \             "
        echo -e "               |     |   .      .  |\     \            "
        echo -e "               |     |             | \     \           "
        echo -e "                \     \            |  \     \          "
        echo -e "                 \     \           |.' \`.    \         "
        echo -e "                  \`.    \         .'     \`.   \        "
        echo -e "            _.._   \`.   \`-. ___ /        /\`.  \`.      "
        echo -e "           '    \"-._|\`\    \`.__)       .'  /    \`.     "
        echo -e "           |         \`-.\     \/      .'   / /\  )|\.  "
        echo -e "            \          _/ / /|/     .'    (_/ / / | \) "
        echo -e "             \\\`._      (__/_/-/   ..'         (_/| |\_) "
        echo -e "                \`\`--._____.-(     \`.            \`-'    "
        echo -e "                             \`--.   \`.                 "
        echo -e "                               (_/\ \\\                "
        echo -e "                                  /_///                "
    elif [ $PERCENT_SUCCES -gt 10 ]; then
        echo -e "$RED Panique pas chef !"
        echo -e "               _-.    _.._ _.-'\`     "
        echo -e "   .-; \ \-'\`    \` _..-'"
        echo -e "  _.-\_\-'\`__...__..'"
        echo -e "-'   __.--'\` / "
        echo -e " _.'\`   \_ _/ "
        echo -e "         |  \ "
        echo -e "         ;   \    .-'\`\`\`'-."
        echo -e "          \\\"  \  /   "   " \ "
        echo -e "           \\\"  \| \".--.--.  |"
        echo -e "            \_  ; / _   _ \ ;"
        echo -e "             | ( (  e _ e  ) )"
        echo -e "              \ '-|   T   |-'_"
        echo -e "               \\\" \   =   /\"  \`\ "
        echo -e "                \  '-...-' ,  \" \ "
        echo -e "                 Y  "    "  \    \ "
        echo -e "                 |\"  .     " \  " \ "
        echo -e "                 |      \" _.-'   \" )"
        echo -e "                 \ \"/\._;'    \"_.;\`"
        echo -e "                  \_\_\.> \".''\`  | "
        echo -e "                  /_/|_) .'    \" /---.."
        echo -e "                   \ '--'    \"     \"   \`\ "
        echo -e "              .-\"\"-.>     \"       ,   \"  |"
        echo -e "             / \"      \"       \"    |     /"
        echo -e "             \   \"  \  \" _.\`--...-'|   \"/"
        echo -e "              '.\"    \.-'         / \" .'"
        echo -e "                '-. \" \       __.'  .'"
        echo -e "                   )   \`\    (_   \"("
        echo -e "                  /   /\_)     \`\   \ "
        echo -e "                 (((_/           \_)))"
    else
        echo -e "$RED On est foutu..."
    fi
fi

echo -e "$BLUE==========================="

rm -f $ref_file_out $my_file_out $my_file_err $ref_file_err

echo -e "$WHITE"
