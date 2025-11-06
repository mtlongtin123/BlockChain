/*
Full name: Marshall Longtin
Student ID: 002438966
Chapman email: longtin@chapman.edu
Course number and section: CPSC 350 - 02
Assignment or exercise number: Programming Assignment 4: Blockchain Ledger
*/


#include "BlockChain.h"
#include <iostream>


BlockChain::BlockChain() {
    size = 0;
    std::string prevHash = "0";
    Block* genesis = new Block(0, "Genesis Block", prevHash);
    m_front = genesis; // output starts on first line
    m_back = genesis;
    //chain[size++] = genesis;
}

BlockChain::~BlockChain(){
    // TO DO: free up memory for each node in the list 
    Block* current = m_front;
    while (current != nullptr){
        Block* nextBlock = current -> m_next;
        delete current;
        current = nextBlock;
    }
}



void BlockChain::deleteList() {
    Block* current = m_front;
    while (current != nullptr) {
        Block* temp = current;
        current = current->m_next;
        delete temp;
    }
}
bool BlockChain::isEmpty() {
    return m_front == nullptr;
}


void BlockChain::addBlock(std::string data){ 
    // method to add a block, 
//always to the end so setting the new node to the back 
    // new block with previous hash 

    Block* newNode = new Block(size, data, m_back -> currentHash);

    if (!isEmpty()) {
        newNode -> m_prev = m_back;
        m_back -> m_next = newNode;

    } else {
        m_front = newNode;
    }
    m_back = newNode;
    ++size;
}
 
void BlockChain::displayChain() {
    Block* current = m_front;
    while (current != nullptr) {
        // following format and printing everything
        std::cout << "Index: " << current->index << "\n";
        std::cout << "Timestamp: " << current->timeStamp << "\n";
        std::cout << "Data: " << current->data << "\n";
        std::cout << "Prev Hash: " << current->previousHash << "\n";
        std::cout << "Curr Hash: " << current->currentHash << "\n\n";
        current = current->m_next;
    }
}


bool BlockChain::validateChain() {
    if (isEmpty()) return true;

    Block* current = m_front;

    while (current->m_next != nullptr){
        Block* next = current -> m_next;

        // Recalculate the hash to verify its integrity
        std::string newHash = current -> calculateHash();
        if (current->getCurrentHash() != current ->currentHash){
            std::cout << "There is a hash mismatch at the block. " << current -> index << "/n";
            return false;
        }
        if (next->previousHash != current->currentHash) {
            std::cout << "Previous hash mismatch at block " << next->index << "\n";
            return false;
        }

        current = next;
    }

    // Gotta verify the last block's hash
    if (current->calculateHash() != current->currentHash) {
        std::cout << "Hash mismatch at last block " << current->index << "\n";
        return false;
    }

    std::cout << "Blockchain is valid.\n";
    return true;
}

void BlockChain::saveToFile(const std::string& filename) {
    std::ofstream outFile(filename); // opening the file 
    Block* current = m_front;
    while (current != nullptr) {
    outFile << current->index << "|"
            << current->timeStamp << "|"
            << current->data << "|"
            << current->previousHash << "|"
            << current->currentHash << "\n";
    current = current->m_next;
}

outFile.close(); // closes file 
}

void BlockChain::loadFromFile(const std::string& filename) {
    std::ifstream inFile(filename);
    std::string line;

    while (std::getline(inFile, line)) {
        std::stringstream ss(line);
        std::string indexStr, timeStr, dataStr, prevHashStr, currHashStr;

        std::getline(ss, indexStr, '|');
        std::getline(ss, timeStr, '|');
        std::getline(ss, dataStr, '|');
        std::getline(ss, prevHashStr, '|');
        std::getline(ss, currHashStr);
        // Create new Block object based on file data
        Block* newBlock = new Block(std::stoi(indexStr), dataStr, prevHashStr);
        newBlock->timeStamp = timeStr;
        newBlock->currentHash = currHashStr;

        if (isEmpty()) {
            m_front = newBlock;
        } else {
            m_back->m_next = newBlock;
            newBlock->m_prev = m_back;
        }
        m_back = newBlock;
        ++size; // when adding a new block increasing the size
    }

    inFile.close(); // closing file 
}