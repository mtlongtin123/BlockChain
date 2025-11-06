/*
Full name: Marshall Longtin
Student ID: 002438966
Chapman email: longtin@chapman.edu
Course number and section: CPSC 350 - 02
Assignment or exercise number: Programming Assignment 4: Blockchain Ledger
*/

#ifndef BLOCK_H // header guards 
#define BLOCK_H
#include <ctime> // get current time
#include <string> 
#include <sstream> // need to convert from one type to another
#include <iostream> // input output
#include <iomanip> // control over input output formatting (hex stuff)

class Block {
    public:
        // Constructors and member functions
        Block(int idx, std::string d, std::string prevHash);
        std::string computeTimeStamp();
        std::string calculateHash();
        
        // Getters for internal data
        bool isEmpty();
        int getSize();
        std::string getHash();
        int getIndex();
        std::string getTimestamp();
        std::string getData();
        std::string getCurrentHash();
        std::string getPreviousHash();

        // Public data members usually should be private...
        std::string timeStamp;
        std::string data;
        std::string previousHash;
        std::string currentHash;

        // Make Blockchain a friend so it can access private internals
        friend class BlockChain;

    private:
        Block* m_next;     // Pointer to next Block 
        Block* m_prev;     // Pointer to previous Block
        int size;          // Not used dynamically, always 1
        int index;         // Position of this block in the chain
};

#endif

/*
What to include
Implement a Block class with the following attributes:
Index: Position in the blockchain.
Timestamp: Time of block creation.
Reference for getting a timestamp in C++: https://www.w3schools.com/cpp/cpp_date.asp 
Data: A string representing the block’s content (i.e., transaction).
Previous Hash: The hash of the previous block.
Current Hash: The hash computed from the 
*/