/*
Add a New Block: Prompt the user for data (e.g., a transaction or message) and create a new block with the current timestamp.
Display the Blockchain: Print out each block’s details in order.
Validate the Blockchain: Run a chain integrity check and report whether the blockchain is valid.
Save Blockchain to File: Allow the user to save the current state of the blockchain to an output file.
Load Blockchain from File: Allow the user to load a previously saved blockchain state from an input file.
Exit 
*/
/*
Full name: Marshall Longtin
Student ID: 002438966
Chapman email: longtin@chapman.edu
Course number and section: CPSC 350 - 02
Assignment or exercise number: Programming Assignment 4: Blockchain Ledger
*/
#include "BlockChain.h"
#include <iostream>


int main() {
    BlockChain myChain;

    bool processing = true;
    while (processing) {
        /*Sample blockchain file format:
        0|Sat Mar 22 06:15:37 2025|Genesis Block|0|ad8
        1|Sat Mar 22 06:15:41 2025|Elia sent Erik 1000 Panther Coins|ad8|11b7
        2|Sat Mar 22 06:15:54 2025|Erik sent Elizabeth 88 Panther Coins|11b7|1386
        3|Sat Mar 22 06:16:17 2025|Elizabeth sent Elia 45 Panther Coins|1386|1347
        */
       // following the file format
        std::cout << "Welcome to your Panther Blockchain Ledger:" << std::endl;
        std::cout << "1. Add a New Block" << std::endl;
        std::cout << "2. Display the Blockchain" << std::endl;
        std::cout << "3. Validate the Blockchain" << std::endl;
        std::cout << "4. Save Blockchain to File" << std::endl;
        std::cout << "5. Load Blockchain from File" << std::endl;
        std::cout << "6. Exit" << std::endl;
        std::cout << "Enter your choice: ";

        int decision;
        std::cin >> decision;
        std::cin.ignore(); // clear newline
        // possible selections 
        if (decision == 1) {
            std::string data;
            std::cout << "Enter block data: ";
            std::getline(std::cin, data);
            myChain.addBlock(data); // adding to data
        }
        else if (decision == 2) {
            myChain.displayChain();
        }
        else if (decision == 3) {
            std::cout << "\nPerforming blockchain validation..." << std::endl;
            myChain.validateChain();
            std::cout << std::endl;
        }
        else if (decision == 4) {
            std::string filename; // allowing user to enter their own filename
            std::cout << "Enter filename to save to: ";
            std::getline(std::cin, filename);
            myChain.saveToFile(filename);
        }
        else if (decision == 5) {
            std::string filename; // allowing user to enter their own filename
            std::cout << "Enter filename to load from: ";
            std::getline(std::cin, filename);
            myChain.loadFromFile(filename);
        }
        else if (decision == 6) {
            std::cout << "Exiting Blockchain Ledger. Goodbye!" << std::endl;
            processing = false;
        }
        else {
            std::cout << "Invalid choice. Please try again." << std::endl;
        }
    }

    return 0;
}

    