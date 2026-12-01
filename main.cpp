#include <iostream>

using namespace std;

//decide if the current question is a Safe Haven question
bool isSafeHaven(int questionNum){
    bool safeHaven;
    switch(questionNum){
        case 5:{
            safeHaven = true;
            break;
            }
        case 10: {
            safeHaven = true;
            break;
            }
        case 15: {
            safeHaven = true;
            break;
            }
        default: {
            safeHaven = false;
            }
    }
    return safeHaven;
}

//Handle choice options if user wants to use a lifeline
void useLifeLine(char answer){
    char correct = answer;
    char incorrect;

    //decide the incorrect answer based on which is correct
    switch(correct){
        case 'A': {
            incorrect = 'C';
            break;
        }
        case 'B': {
            incorrect = 'D';
            break;
        }
        case 'C': {
            incorrect = 'B';
            break;
        }
        case 'D': {
            incorrect = 'A';
            break;
        }

    }

    //display the options that give user 50/50 chance of guessing correctly
    cout<<"You've chosen to use your 50/50 lifeline!";
    cout<<"\n\nYour options to choose from are now: "
        <<"option "<< incorrect << " or option "<< correct << ": ";
}

//this function decides if the user's answer is correct or not
bool handleAnswer(char answer, char choice){
    bool correct;

    //this handles invalid answers
    bool validChoice;
    if(choice != 'A' && choice != 'B' &&
       choice != 'C' && choice !='D'){
        validChoice = false;
       } else {
       validChoice = true;}

    while(!validChoice){
        cout<<"\nInvalid choice. Try again.\n";
        cin>>choice;
        choice = toupper(choice);
        if(choice != 'A' && choice != 'B' &&
           choice != 'C' && choice !='D'){
                validChoice = false;
        } else {
            validChoice = true;
        }
    }

    return answer == choice;
}

//update take home reward based on which Safe Haven question was answered correctly
int updateTakeHome(int questionNum, int& takeHome){
    int newTakeHome = takeHome;
    if(questionNum == 5){
        newTakeHome = 1000;
    } else if(questionNum == 10){
        newTakeHome = 32000;
    } else if (questionNum == 15){
        newTakeHome = 1000000;
    }

    return newTakeHome;
}

//updates question value based on question number, otherwise value doubles
int updateQuestionValue(int questValue){
    int value = questValue;
    switch(value){
        case 200: {
            value = 300;
            break;
        }
        case 300: {
            value = 500;
            break;
        }
        case 64000: {
            value = 125000;
            break;
        }
        default: {
            value *= 2;
        }
    }

    return value;
}



int main()
{
    cout<<"$$$$$$$$-------Who Wants To Be A Millionaire?-------$$$$$$$$"<<endl;
    cout<<"Programmed by: Ryan Rustemeyer";

    //Explain the rules of the game
    cout<<"\n\nHere's the rules:";
    cout<<"\n\t1. You'll have 15 questions that progressively get more difficult.\n\t\tEach question is worth a specific amount of money"
        <<" that increases the farther you get.";

    cout<<"\n\n\t2. You get a lifeline to help you along the way. You're only able to use it once. Your lifeline is: "
        <<"\n\t\t- 50/50: removes 2 wrong answers, leaving you with one correct choice and one incorrect choice.";

    cout<<"\n\n\t3. There are 3 Safe Haven questions (question 5, 10, and 15)."
        <<"\n\t\t- If you get a Safe Haven question wrong, you leave with nothing.\n\t\t- If you answer correctly, "
        <<"you're guaranteed a minimum prize until the next Safe Haven question:\n\t\t\t$1,000 at Question 5"
        <<"\n\t\t\t$32,000 at Question 10 \n\t\t\t$1 million at Question 15";

    //User selects start
    cout<<"\n\nThat's all of the rules!";

    char begin;
    while (begin != 'Y'){
        cout<<"\nAre you ready to begin? (Y/N) ";
        cin>>begin;
        begin = toupper(begin);
        if(begin == 'Y'){
            break;
        } else if (begin == 'N'){
            cout<<"\nCome back later when you're ready to play!";
            return 0;
        } else {
            cout<<"\nInvalid choice. Try again!\n";
        }
    }

//Store all of my questions
    string questions[15] =
    {
        "Where traditionally do birds fly in winter?", "Which of the following is NOT a Bird of Prey?",
        "Who is the alter ego of Norman Osborn in the 2002 film Spider-Man?",

        "In the children's book series, where is Paddington Bear originally from?",
        "Traditionally, mozzarella cheese is made from the milk of which Animal?",
        "Which breed of dog is traditionally used for hunting hares?",

        "The Starbucks coffee company was founded in which US City?",
        "The Black Swan is native to which Country?",
        "Which insect shorted out an early supercomputer and inspired the term \"computer bug\"?",

        "The Royal Albert Hall was named after the husband of which British monarch?",
        "During WWII, U.S. soldiers used the first commercial aerosol cans to hold what?",
        "Although he and his wife never touched a light switch for fear of being shocked, who was the first president to have electricity in the White House?",

        "Which of the following landlocked countries is entirely contained within another country?",
        "What name is given to the part of a Logarithm after the decimal point?",
        "In addition to his career as an astrologer and \"prophet,\" Nostradamus published a 1555 treatise that included a section on what?",

    };

    //Store answer choices to questions
    string options[15] = {
        "\nA) North B) East C) South D) Ibiza",
        "\nA) Owl B) Buzzard C) Eagle D) Sparrow",
        "\nA) Red Dragon B) Yellow Peril C) Green Goblin D) Silver Shadow",
        "\nA) India B) Peru C) Canada D) Iceland ",
        "\nA) Sheep B) Goat C) Moose D) Buffalo",

        "\nA) Dachshund B) Beagle C) Great Dane D) Border Collie",
        "\nA) Seattle B) Dallas C) Miami D) Boston",
        "\nA) India B) Mexico  C) Brazil D) Australia",
        "\nA) Moth B) Roach C) Fly D) Japanese Beetle",
        "\nA) Elizabeth B) Anne C) Mary D) Victoria",

        "\nA) Cleaning fluid B) Antiseptic C) Insecticide D) Shaving cream",
        "\nA) Ulysses S. Grant B) Benjamin Harrison C) Chester A. Arthur D) Andrew Johnson",
        "\nA) Lesotho B) Burkina Faso C) Mongolia D) Luxembourg",
        "\nA) Mantilla B) Manumit C) Mantissa D) Manzanilla",
        "\nA) Training parrots to talk B) Cheating at card games C) Digging graves D) Making jams and jellies"
    };

    //store the correct answers to the questions
    char answers[15] =
    {
        'C', 'D', 'C', 'B', 'D', 'B', 'A', 'D', 'A', 'D', 'C', 'B', 'A', 'C', 'D'

    };

    //track correct answers, Safe Haven questions, and if the lifeline has been used
    bool correct = true;
    bool safeHaven = false;
    bool lifeLineUsed = false;

    //track question number, value, and take home reward
    int questionNum = 1;
    int questionValue = 100;
    int takeHomeReward = 0;

    //track answers
    char lifeLineInput;
    char inputAnswer;


    //keep looping through questions when user answers correctly
    while (correct&&questionNum<=15){
        for (int i = 0; i < 15; i++){
            cout<<"\n\nCurrent value: $"<<questionValue<<endl;

            //is this a Safe Haven question?
            safeHaven = isSafeHaven(questionNum);

            /* if its a Safe Haven question, display if the user will be able to take
               home money, or if the take home money will be increased */
            if(safeHaven){
                cout<<"This is a Safe Haven question! Guess correctly and your "
                <<"take home reward increases!\n";
            }

            //display the question and the answer options
            cout<<"Question "<<questionNum<<": "<<questions[i]<<endl<<options[i]<<endl;

            //ask if they want to use a lifeline
            if(!lifeLineUsed){
                    while(lifeLineInput != 'Y'||lifeLineInput != 'N'){
                        cout<<"\nWould you like to use a lifeline? (Y/N) ";
                        cin>>lifeLineInput;
                        lifeLineInput = toupper(lifeLineInput);

                        //if yes, call function to display one correct and one incorrect answer
                            if(lifeLineInput == 'Y'){
                                useLifeLine(answers[i]);
                                lifeLineUsed = true;
                                break;
                            } else if (lifeLineInput == 'N'){
                                cout<<"\nContinue with your answer: ";
                                break;
                            } else {
                                cout<<"\nInvalid answer. Try again.";
                                }
                    }
            }

            //get my answer, call function to see if they guessed correctly
            cin>>inputAnswer;
            inputAnswer = toupper(inputAnswer);
            correct = handleAnswer(answers[i], inputAnswer);

            //reached the end and answered correctly, you win!
            if (correct && questionNum == 15){
                cout<<"\n\n$$$$$$--- Congratulations! You just won the game and a million dollars! ---$$$$$$";
                questionNum++;//update question number to break out of while loop too
                break;

            } //answered correct on a Safe Haven, update the take-home reward and question value
            else if (correct && safeHaven){
                questionValue = updateQuestionValue(questionValue);
                takeHomeReward = updateTakeHome(questionNum, takeHomeReward);
                cout<<"\n\nYou answered your Safe Haven question correctly! You get to take home $"
                    <<takeHomeReward<<" even if you get the next question wrong";
                questionNum++;

            } //answered correctly, update question value
            else if(correct){
                questionValue = updateQuestionValue(questionValue);
                cout<<"\n\nYou were right! You get to move on to the next question";
                questionNum++;

            } //got it incorrect on a Safe Haven question, no take home pay and you lose
            else if(!correct && safeHaven){
                takeHomeReward = 0;
                cout<<"\n\nSorry! You answered incorrectly. Since this is a Safe Haven question, you leave"
                <<" without a take-home reward and lose the game, better luck next time!";
                break;

            } /*got it incorrect on a regular question after you've answered a
                Safe Haven question correct, you get to take home money */
            else if (!correct && takeHomeReward > 0){
                cout<<"\n\nSorry! You answered incorrectly. However, the good news is that"
                << " you've answered a Safe Haven question correctly before this! You get to take home $"
                <<takeHomeReward<<" Congratudolences! (congrats and condolences)";
                break;

            } //answered it incorrect before a Safe Haven question, no take home pay and you lose :(
            else if(!correct){
                cout<<"\n\nSorry! You answered incorrectly. You lose the game, better luck next time!";
                break;
            }


        }
    }


    return 0;
}
