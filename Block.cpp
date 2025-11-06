/*
Full name: Marshall Longtin
Student ID: 002438966
Chapman email: longtin@chapman.edu
Course number and section: CPSC 350 - 02
Assignment or exercise number: Programming Assignment 4: Blockchain Ledger
*/

#include "Block.h"

Block::Block(int idx, std::string d, std::string prevHash) {
    index = idx; //block positioning
    data = d; // message stored in a block
    previousHash = prevHash; // hash of previous block used for for the validating method
    timeStamp = computeTimeStamp(); // obtaining time of block creation
    currentHash = calculateHash(); // calculating the hash based on what the block contains
    size = 1; // block size
    m_next = NULL; // pointer to next
    m_prev = NULL; // pointer previous 
}



std::string Block::computeTimeStamp(){
    time_t now = time(0); // gets the current time 
    char* dt = ctime(&now); // converts to a string
    std::string ts(dt);
    ts.pop_back(); // Removes newline
    return ts;
}


// Simple custom hash function (no stringstream)
std::string Block::calculateHash() {
    std::string input = std::to_string(index) + timeStamp + data + previousHash;

    unsigned int hash = 0;
    for (char c : input) {
        hash = hash * 31 + c;
    }

    std::stringstream ss;
    ss << std::hex << (hash % 10000); // Keep hash short and in hex also formatted
    return ss.str();
}
// getters that return private member values
std::string Block::getCurrentHash(){
    return currentHash;
}
std::string Block::getPreviousHash(){
    return previousHash;
}

int Block::getIndex(){
    return index;
}
std::string Block::getTimestamp(){
    return timeStamp;
}
std::string Block::getData(){
    return data;
}

bool Block::isEmpty(){ // check if empty
    return (size == 0);
}

int Block::getSize(){
    return size;
}