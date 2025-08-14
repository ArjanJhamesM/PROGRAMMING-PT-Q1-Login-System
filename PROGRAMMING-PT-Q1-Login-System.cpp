#include <iostream>
#include <string>
#include <limits>
using std::cin;
using std::cout;
using std::endl;
using std::string;

bool isProgramRunning = true; // flag for exit logic

// flags for login stages
bool isSigningUp = true;
bool isLoggingIn = false;

void retrieveUserInput(string messageToUser, string &variableToStoreUserInput) {
    cout << messageToUser << ":\n"; // to be able to customize the message according to needed input
    cin >> variableToStoreUserInput; // for checking user's choice
}

void confirmSignupReturn() { // prompt after successful login
    string signupReturnConfirmationInput = ""; // temporary variable for retrieving input

    retrieveUserInput("Return to sign up? (y | n)", signupReturnConfirmationInput);

    char validatedSignupReturnConfirmationInput = signupReturnConfirmationInput[0]; // based on the required input above

    if (validatedSignupReturnConfirmationInput == 'y' || validatedSignupReturnConfirmationInput == 'Y') {
        // brings user back to sign up stage
        isLoggingIn = false;
        isSigningUp = true;
    }
    else if (validatedSignupReturnConfirmationInput != 'n' && validatedSignupReturnConfirmationInput != 'N') {
        // if first character is not char 'y' or 'n'
        cout << "Invalid input.\n";
    }
}

void askQuitConfirmation() { // should the user wish not to continue with the login system
    string exitConfirmationInput = "";

    retrieveUserInput("Exit program? (y | n)", exitConfirmationInput);

    char validatedExitConfirmationInput = exitConfirmationInput[0];

    if (validatedExitConfirmationInput == 'y' || validatedExitConfirmationInput == 'Y') {
        isProgramRunning = false; // to close the program as the login system is enclosed in while loop
    }
    else if (validatedExitConfirmationInput != 'n' && validatedExitConfirmationInput != 'N') {
        // in case the user did not correctly typed 'n'
        cout << "Invalid input.\n";
    }
}

void awaitExitConfirmation() { // if the program can no longer proceed and needs to close
    cout << "Press Enter to exit...\n"; // wait for user input so the program doesn't close without warning
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // flush leftover newline
    string input; // temporary variable
    std::getline(cin, input); // give user chance to see warning
    isProgramRunning = false;
}

struct loginInfo { // template for array that stores all login info
    string username;
    string password;
};

// to make code self-documenting
const int MAX_USER_COUNT = 4;
const string EMPTY_STRING = "";

int main() {
    string inputUsername = EMPTY_STRING;
    string inputPassword = EMPTY_STRING;

    int createdUserCount = 0;

    loginInfo loginInfoContainer[MAX_USER_COUNT]; // array that stores all login info

    while (isProgramRunning) { // for entire program to be terminated at command
        if (createdUserCount == MAX_USER_COUNT) // to make data fixed-size
        {
            cout << "Warning: maximum users created. Cannot create more users.\n";
            awaitExitConfirmation();
            if (!isProgramRunning)
                return 0;
        }

        bool isUserExisting = false; // flag for checking duplicates

        while (isSigningUp) {
            isUserExisting = false; // resets status after an attempt to create duplicate username 

            retrieveUserInput("Create your username", inputUsername);

            // iterates over all existing structs in struct array
            for (loginInfo existingLoginInfo : loginInfoContainer)
            {
                if (existingLoginInfo.username != EMPTY_STRING && inputUsername == existingLoginInfo.username)
                {
                    cout << "Warning: Username already exists.\n";

                    inputUsername = inputPassword = EMPTY_STRING;

                    isUserExisting = true;
                    // cannot proceed to password as it returns user back to new username input

                    continue; // restart while loop after this check
                }
            }

            if (!isUserExisting) {
                // proceeding because there was no attempt to make a duplicate username
                loginInfoContainer[createdUserCount].username = inputUsername; // store input to struct array for login

                retrieveUserInput("Create your password", inputPassword);

                loginInfoContainer[createdUserCount].password = inputPassword; // store input to struct array for login

                createdUserCount++; // because a new account was made

                inputUsername = inputPassword = EMPTY_STRING; // reset for next input retrieval

                // to proceed to login stage
                isSigningUp = false;
                isLoggingIn = true;
            }
        }

        while (isLoggingIn) { // log in stage
            bool isUserFound = false; // flag for successfully finding existing usernames

            retrieveUserInput("Log in with your username", inputUsername);
            retrieveUserInput("Log in with your password", inputPassword);

            for (loginInfo existingLoginInfo : loginInfoContainer) {
                if (inputUsername == existingLoginInfo.username && inputPassword == existingLoginInfo.password) {
                // password matches username
                    cout << "Logged in.\n";

                    inputUsername = inputPassword = EMPTY_STRING;

                    // to terminate program if user says to do so
                    askQuitConfirmation();
                    if (!isProgramRunning)
                        return 0;

                    confirmSignupReturn(); // should the user wish to create another account

                    isUserFound = true; // stops code for handling missing usernames from running

                    break;
                }
                else if (inputUsername == existingLoginInfo.username && inputPassword != existingLoginInfo.password) {
                // password doesn't match username
                    cout << "Error: Invalid password.\n";

                    inputUsername = inputPassword = EMPTY_STRING;

                    askQuitConfirmation();
                    if (!isProgramRunning)
                        return 0;

                    confirmSignupReturn();

                    isUserFound = true;

                    break;
                }
                
            }

            if (!isUserFound) // code for handling missing usernames
            {
                cout << "Warning: No username found.\n";

                inputUsername = inputPassword = EMPTY_STRING;

                askQuitConfirmation();
                if (!isProgramRunning)
                    return 0;

                confirmSignupReturn();

                break;
            }
        }
    }
    return 0; // exits program
}
