#include <iostream>
using namespace std;


class TowerOfHanoi {
private:
    int totalDisks;

public:

  
    TowerOfHanoi(int disks) {
        totalDisks = disks;
    }

  
    void solveHanoi(int numberOfDisks,
                    char sourceRod,
                    char destinationRod,
                    char auxiliaryRod) {

       
        if (numberOfDisks == 1) {

            cout << "Move Disk 1 from "
                 << sourceRod
                 << " to "
                 << destinationRod
                 << endl;

            return;
        }

        // Step 1
        solveHanoi(numberOfDisks - 1,
                   sourceRod,
                   auxiliaryRod,
                   destinationRod);

        // Step 2
        cout << "Move Disk "
             << numberOfDisks
             << " from "
             << sourceRod
             << " to "
             << destinationRod
             << endl;

        // Step 3
        solveHanoi(numberOfDisks - 1,
                   auxiliaryRod,
                   destinationRod,
                   sourceRod);
    }

    void startGame() {

        cout << "===== TOWER OF HANOI =====" << endl;

        cout << "Total Disks: "
             << totalDisks
             << endl << endl;

        solveHanoi(totalDisks, 'A', 'C', 'B');
    }
};

int main() {

    int disks;

    cout << "Enter Number of Disks: ";
    cin >> disks;

   
    TowerOfHanoi game(disks);

   
    game.startGame();

    return 0;
}