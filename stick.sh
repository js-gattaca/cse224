#!/bin/bash
function print_pile() {
    for ((i = 0; i < "${1}"; i++)); do
        echo -n "|"
    done
    echo " (${1})"
}

function get_num_sticks() {
    echo "Welcome to my matchstick game!"
    read -r -p "How many sticks would you like to play with? " num_of_sticks
    while [[ ! "${num_of_sticks}" =~ ^[0-9]+$ ]] || [[ "${num_of_sticks}" -lt 10 ]];do
        echo "Must be a valid integer, at least 10"
        echo -n "How many sticks would you like to play with? "
        read num_of_sticks
    done
    echo "We will be playing with $num_of_sticks of stick(s)"
}

function first_turn() {
    read -r -p "Who should go first? Enter u for user and c for computer: " turn
    while [[ ! "$turn" =~ ^[uc]$ ]];do
        echo "You must enter u or c"
        read -r -p "Who should go first? Enter u for user and c for computer: " turn
    done

    if [[ "$turn" == "u" ]]; then
        echo "The user will go first"
    else
        echo "The computer will go first"
    fi
}

function computer_turn() {
    local pick=$((num_of_sticks % 4))
    if (( pick == 0 || pick == 1 ));then
        echo "I take 1 stick"
        num_of_sticks=$((num_of_sticks-1))
    else
        echo "I take $pick sticks"
        num_of_sticks=$((num_of_sticks-pick))
    fi
}

function user_turn() {
    local pick
    local cheating=0
    while true;do
        read -r -p "How many sticks do you take (1-3)? " pick
        if [[ ! "$pick" =~ ^[1-3]$ ]] || [[ "$pick" -gt "$num_of_sticks" ]];then
            ((cheating++))
            if (( cheating == 2 )); then
                echo "Fine, you lose!"
                exit
            fi
            echo "Hey that's cheating: try again"
        else
            num_of_sticks=$((num_of_sticks - pick))
            break
        fi
    done
}

get_num_sticks
first_turn

echo "Each turn, a player can take 1, 2 or 3 sticks"
echo "Whoever takes the last stick wins."
echo "Good luck!"

echo -n "Initial pile: "
print_pile $num_of_sticks

while true;do
    if [[ "$turn" == "u" ]];then
        user_turn
        if (( num_of_sticks <= 0 )); then
            echo "You win!"
            break
        fi
        turn=c
    else
        sleep 1
        computer_turn
        if (( num_of_sticks <= 0 )); then
            echo "I win!"
            break
        fi
        turn=u
    fi
    echo -n "Remaning pile:"
    print_pile $num_of_sticks
done

