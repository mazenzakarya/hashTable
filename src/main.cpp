#include <iostream>
using namespace std;

class Node{
    public:
    string key;
    string value;
    Node *next;
    Node(string key, string value){
        this->key = key;
        this->value = value;
        this -> next = nullptr;
    }
};

class HashTable{
    private:
        // Node* table;
        Node **table;
        int size;
    public:
        HashTable(int size){
            this -> size = size;
            table = new Node*[size]{};
        }

        // int getHashFunction(int key){
        //     return key % size;
        // }

        unsigned long int getHashFunction(string key) {

            unsigned long int hashValue = 0;

            for(int i = 0; i < key.length(); i++) {
                hashValue = hashValue * 31 + key[i];
            }

            return hashValue%size;
        }
        void insert(string key, string value){
            int index = getHashFunction(key);
            Node *current = table[index];
            while(current!= nullptr){
                if(current -> key == key){
                    current -> value = value;
                    return;
                }
                    current = current->next;
            }
            Node *newNode = new Node(key, value);
            newNode -> next = table[index];
            table[index] = newNode;
        }

        string search(string key){
            int index = getHashFunction(key);

            Node *current = table[index];
            while(current != nullptr){
                if(current -> key == key){
                    return current -> value;
                }
                current = current -> next;
            }
            return "Not found";
        }

        //display
        void display(){
            for(int i = 0; i < size; i++){
                Node *current = table[i];
                cout << "Index " << i << ": ";
                while(current != nullptr){
                    cout << "Key : ";
                    cout << current -> key << " -> ";
                    cout << "Value : ";
                    cout << current -> value << " -> ";

                    current = current -> next;
                }
                cout  << endl;
            }
        }
        ~HashTable(){
            for(int i = 0; i< size; i++){
                Node * current = table [i];
                while(current != nullptr){
                    Node * temp = current->next;
                    delete current;
                    current = temp;
                }
            }
            delete[] table;

        }


};
int main(){

    HashTable ht(10);

    ht.insert("name", "mazen");
    ht.insert("age", "22");
    ht.insert("city", "cairo");
    ht.display(); //expected output: Index 0: Key : name -> Value : mazen -> Index 1: Key : age -> Value : 22 -> Index 2: Key : city -> Value : cairo ->
    ht.insert("name", "ahmed");
    ht.display(); //expected output: Index 0: Key : name -> Value : ahmed -> Index 1: Key : age -> Value : 22 -> Index 2: Key : city -> Value : cairo ->
    cout << ht.search("name") << endl; //expected output: ahmed
    

    // class 

    cout<<"Hello, World!" << std::endl;

    return 0;
}