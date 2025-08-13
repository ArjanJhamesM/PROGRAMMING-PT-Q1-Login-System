#include <iostream>
using std::cin;
using std::cout;
using std::endl;
using std::string;

// for the exit logic
bool is_program_running = true;
string exit_confirmation_input = "";

void ask_exit_confirmation()
{ // prompt after complete calculation
    cout << "Exit program? (y | n): ";
    cin >> exit_confirmation_input;

    char validated_exit_confirmation_input = exit_confirmation_input[0]; // based on the required input above

    if (validated_exit_confirmation_input == 'y')
    {
        is_program_running = false; // to close the program as the calculator is enclosed in while loop
    }
    else if (validated_exit_confirmation_input != 'n')
    { // if first character is not char 'y' or 'n'
        cout << "Invalid input." << endl;
    }
    else if (validated_exit_confirmation_input == 'n')
    {
        
    }
}

struct loginInfo {
    string username;
    string password;
};

const int MAX_USER_COUNT = 8;
const int MAX_PASSWORD_LENGTH = 32;

int main() {
    string inputUsername = "";
    string inputPassword = "";

    int createdUserCount = 0;

    loginInfo loginInfoStruct[MAX_USER_COUNT]; // TODO: warn user if max user count has been reached

    while (true) {
        // if (createdUserCount == MAX_USER_COUNT + 1) {
        //     // prompt user to exit; set while loop to false
            
        // }

        // TODO: abstract for sign up prompts
        cout << "Create your username:\n";
        cin >> inputUsername;

        for (loginInfo existingInfo : loginInfoStruct) {
            if (inputUsername == existingInfo.username) {
                cout << "Username already exists";

                inputUsername = "";

                break;
                // TODO: restart sign up
            }
        }

        // TODO: abstract for different variables
        loginInfoStruct[createdUserCount].username = inputUsername;

        cout << loginInfoStruct[createdUserCount].username << "\n";

        // duplicate
        cout << "Create your password:\n";
        cin >> inputPassword;

        // duplicate
        loginInfoStruct[createdUserCount].password = inputPassword;

        cout << loginInfoStruct[createdUserCount].password << "\n";

        // separate, not from duplicate
        createdUserCount++;

        // TODO: abstract for any variable
        inputUsername = inputPassword = "";

        // TODO: abstract for login prompts
        cout << "Log in username:\n";
        cin >> inputUsername;

        // duplicate
        cout << "Log in password:\n";
        cin >> inputPassword;

        for (loginInfo i : loginInfoStruct) {
            if (inputUsername == i.username && inputPassword == i.password) {
                cout << "username found\n";

                // duplicate
                inputUsername = inputPassword = "";

                break;
            }
            else if (inputUsername == i.username && inputPassword != i.password) {
                cout << "invalid password\n";

                // duplicate
                inputUsername = inputPassword = "";

                break;
            }
            else if (inputUsername != i.username)
            {
                cout << "no username found\n";

                // duplicate
                inputUsername = inputPassword = "";

                break;
            }
        }

        
    }
    

    

    



    return 0;
}