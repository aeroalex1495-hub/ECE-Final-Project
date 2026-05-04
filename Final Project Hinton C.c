
#include <windows.h>



#include <stdio.h>
#include <stdlib.h>
#include <time.h>








//START OF THE PRECODE//












typedef struct Card {
    char suit;      // 'H', 'D', 'C', 'S'
    char face;      // 'A', '2'...'9'
    struct Card* next;
} Card;








//PROTOTYPES//








Card* createDeck();
void shuffleDeck(Card* head);
void dealCards(Card** deck, Card** player, Card** pc);




void addCard(Card** hand, char suit, char face);
void removeCardsByFace(Card** hand, char face);
int countFace(Card* hand, char face);




int askForCard(Card** asker, Card** opponent, char face);
void goFish(Card** deck, Card** hand, char face);
void checkBooks(Card** hand, int* score);




void printHand(Card* hand);
int isValidInput(char face);
char drawRandomFace(Card* hand);








//CARD ASSIGNMENTS//








char suits[] = {'H','D','C','S'};
char faces[] = {'A','2','3','4','5','6','7','8','9'};




const char* getSuitSymbol(char suit) {
    switch (suit) {
        case 'H': return "♥";
        case 'D': return "♦";
        case 'C': return "♣";
        case 'S': return "♠";
        default: return "?";
    }
}




void shuffleDeck(Card* head) {
    Card* arr[36];
    Card* temp = head;
    int i = 0;




    while (temp != NULL) {
        arr[i++] = temp;
        temp = temp->next;
    }




    for (int j = 0; j < 100; j++) {
        int a = rand() % 36;
        int b = rand() % 36;




        char tempFace = arr[a]->face;
        char tempSuit = arr[a]->suit;




        arr[a]->face = arr[b]->face;
        arr[a]->suit = arr[b]->suit;




        arr[b]->face = tempFace;
        arr[b]->suit = tempSuit;
    }
}
















void goFish(Card** deck, Card** hand, char face) {
    if (*deck == NULL) return;




    Card* drawn = *deck;
    *deck = (*deck)->next;




    drawn->next = *hand;
    *hand = drawn;




}




void checkBooks(Card** hand, int* score) {
    char faces[] = {'A','2','3','4','5','6','7','8','9'};




    for (int i = 0; i < 9; i++) {
        if (countFace(*hand, faces[i]) == 4) {
            removeCardsByFace(hand, faces[i]);
            (*score)++;
            printf("Book of %c's completed!\n", faces[i]);
        }
    }
}




Card* createDeck() {
    Card* deck = NULL;




    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 9; j++) {
            Card* newCard = (Card*)malloc(sizeof(Card));




            newCard->suit = suits[i];
            newCard->face = faces[j];




            newCard->next = deck;  // insert at head
            deck = newCard;
        }
    }




    return deck;
}




void dealCards(Card** deck, Card** player, Card** pc) {
    for (int i = 0; i < 6; i++) {




        // Player gets a card
        if (*deck != NULL) {
            Card* temp = *deck;
            *deck = (*deck)->next;




            temp->next = *player;
            *player = temp;
        }




        // PC gets a card
        if (*deck != NULL) {
            Card* temp = *deck;
            *deck = (*deck)->next;




            temp->next = *pc;
            *pc = temp;
        }
    }
}




void printHand(Card* hand) {
    printf("[ ");




    while (hand != NULL) {
        printf("%c%s ", hand->face, getSuitSymbol(hand->suit));
        hand = hand->next;
    }




    printf("]\n");
}




int isValidInput(char face) {
    return (face == 'A' || (face >= '2' && face <= '9'));
}








int askForCard(Card** asker, Card** opponent, char face) {
    Card* curr = *opponent;
    Card* prev = NULL;




    int found = 0;




    while (curr != NULL) {
        if (curr->face == face) {
            found = 1;




            if (prev == NULL) {
                *opponent = curr->next;
            } else {
                prev->next = curr->next;
            }




            Card* temp = curr;
            curr = curr->next;




            temp->next = *asker;
            *asker = temp;




        } else {
            prev = curr;
            curr = curr->next;
        }
    }




    return found;
}




int countFace(Card* hand, char face) {
    int count = 0;




    while (hand != NULL) {
        if (hand->face == face) {
            count++;
        }
        hand = hand->next;
    }




    return count;
}




void removeCardsByFace(Card** hand, char face) {
    Card* curr = *hand;
    Card* prev = NULL;




    while (curr != NULL) {
        if (curr->face == face) {




            if (prev == NULL) {
                *hand = curr->next;
            } else {
                prev->next = curr->next;
            }




            Card* temp = curr;
            curr = curr->next;




            free(temp);




        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}




char drawRandomFace(Card* hand) {
    if (hand == NULL) return 'A';




    int count = 0;
    Card* temp = hand;




    while (temp != NULL) {
        count++;
        temp = temp->next;
    }




    int index = rand() % count;




    temp = hand;
    for (int i = 0; i < index; i++) {
        temp = temp->next;
    }




    return temp->face;
}








//MAIN STARTS NOW//

#include <windows.h>



int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    srand(time(NULL));


    int playAgain = 1;


    while (playAgain) {


        printf("\n        =============================\n");
        printf("  WELCOME TO GO FISH! BEST OF LUCK TO YOU!\n");
        printf("        =============================\n");


        int mode;
        printf("Choose difficulty:\n");
        printf("1 = Easy\n");
        printf("2 = Hard\n");
        scanf("%d", &mode);


        // RESET ALL GAME STATE
        Card* deck = createDeck();
        Card* playerHand = NULL;
        Card* pcHand = NULL;


        int playerScore = 0;
        int pcScore = 0;


        char cpuMemory[20];
        int memorySize = 0;


        shuffleDeck(deck);
        dealCards(&deck, &playerHand, &pcHand);


        printf("\nPREPARE TO LOSE!\n");


        char lastPcChoice = '\0';
        // =========================
        // MAIN GAME LOOP
        // =========================
        while ((playerScore + pcScore) < 9) {


            // =====================
            // PLAYER TURN
            // =====================
            int playerTurn = 1;


            while (playerTurn && (playerScore + pcScore) < 9) {
                playerTurn = 0;


                printf("\nYour current hand:\n");
                printHand(playerHand);


                char choice;
                printf("Ask for a card (A-9): ");
                scanf(" %c", &choice);


                if (!isValidInput(choice)) {
                    printf("Invalid input!\n");
                    playerTurn = 1;
                    continue;
                }


                if (askForCard(&playerHand, &pcHand, choice)) {
                    printf("Nice! You guessed right! Go again.\n");
                    playerTurn = 1;
                }
                else {
                    printf("Go Fish!\n");


                    if (deck != NULL) {
                        Card* drawn = deck;
                        goFish(&deck, &playerHand, choice);


                        printf("You drew: %c%s\n", drawn->face, getSuitSymbol(drawn->suit));


                        if (drawn->face == choice) {
                            printf("Lucky draw! Go again.\n");
                            playerTurn = 1;
                        }
                    }
                }


                checkBooks(&playerHand, &playerScore);
            }


            // =====================
            // PC TURN
            // =====================
       
            int pcTurn = 1;


            while (pcTurn && (playerScore + pcScore) < 9) {
                pcTurn = 0;


                char pcChoice = drawRandomFace(pcHand);
if (pcChoice == lastPcChoice) {
    pcChoice = drawRandomFace(pcHand);
}
lastPcChoice = pcChoice;


                printf("\nPC asks for: %c\n", pcChoice);


                if (askForCard(&pcHand, &playerHand, pcChoice)) {
    printf("PC got cards and goes again.\n");
    pcTurn = 1; } else {
    // Remove pcChoice from memory since player no longer has it
    for (int i = 0; i < memorySize; i++) {
        if (cpuMemory[i] == pcChoice) {
            cpuMemory[i] = cpuMemory[--memorySize];
            break;
            printf("PC goes fishing...\n");


                }
    }


                    if (deck != NULL) {
                        Card* drawn = deck;
                        goFish(&deck, &pcHand, pcChoice);


                        if (drawn->face == pcChoice) {
                            printf("PC drew its card! Goes again.\n");
                            pcTurn = 1;
                        }
                    }
                }


                checkBooks(&pcHand, &pcScore);
            }
        }


        // =========================
        // END SCREEN
        // =========================
        printf("\n=============================\n");
        printf("        GAME OVER\n");
        printf("=============================\n");


        printf("You: %d books\n", playerScore);
        printf("PC : %d books\n", pcScore);


        if (playerScore > pcScore) {
            printf("🎉 YOU WIN!\n");
        }
        else if (pcScore > playerScore) {
            printf("💻 PC WINS!\n");
        }
        else {
            printf("🤝 IT'S A TIE!\n");
        }


        // =========================
        // RESTART OPTION
        // =========================
        printf("\nPlay again? (1 = yes, 0 = no): ");
        scanf("%d", &playAgain);


        // 
    }


    printf("\nThanks for playing Go Fish!\n");
    return 0;
}









