/*
Full name: Marshall Longtin
Student ID: 002438966
Chapman email: longtin@chapman.edu
Course number and section: CPSC 350 - 02
Assignment or exercise number: Programming Assignment 4: Blockchain Ledger
*/

#ifndef BLOCKCHAIN_H
#define BLOCKCHAIN_H
#include "Block.h"
#include <ctime> 
#include <fstream>
#include <string>
#include <sstream>
#include <cstdlib>


class BlockChain{
    private:
        //int capacity; dont use these both
        //int index;
        int size; // tracks # of blocks
        
        
    public:
    
        BlockChain(); // constructor
        ~BlockChain(); // deconstructor
        bool isEmpty(); // checks if blockchain is empty
        Block* newNode; // used in add and load
        void addBlock(std::string data);  
        bool validateChain(); // makes sure the data is valid
        void displayChain(); //prints the output
        void saveToFile(const std::string& filename); // writes results to file
        void loadFromFile(const std::string& filename); // saves to file
        void deleteList();  // deletes the list
        //std::string intToHexStream(int num)
    protected:
        Block* m_front; // head of linked list
        Block* m_back; // tail of linked list
        
        
        
    
};

#endif 
/*
What to include: 
        Index: The position of the block in the chain.
        Timestamp: The time when the block was created.
        Data: The information stored in the block (i.e., transactions).
        Previous Hash: The hash value of the previous block in the chain.
        Current Hash: A hash computed from the block’s own content
         (including the index, timestamp, data, and previous hash).
         Implement a Blockchain class to manage the chain of blocks. It should: 
        Start with a Genesis Block in the constructor.
        The Genesis Block is the first block of the chain, and it is made with a predefined value. E.g. current time stamp and “Genesis Block” as the transaction data. 
        Provide a method to add a new block. This method must compute the new block’s hash using your custom hash function and link it to the previous block.
        Provide a method to validate the chain by ensuring:
        Each block’s stored previous hash matches the computed hash of the preceding block.
        Each block’s current hash is correctly computed based on its contents.
        File Input/Output Operations:
        Save the Blockchain to a File: Write the entire blockchain to an output file (e.g., each block on a separate line with fields separated by a pipe (|)).
        Load the Blockchain from a File: Read the blockchain state from an input file to reconstruct the chain, thereby allowing the blockchain to be restored between program executions.


        */