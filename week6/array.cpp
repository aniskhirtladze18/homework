#include <iostream>
using namespace std;

void ArrayModification(int [], int);
void ElementModification(int);

int main(){
    const int arrayNum{5};
    int a[ arrayNum] = {1, 3, 5, 7, 9,};

    cout << "Initial array: ";

    for ( int i = 0; i < arrayNum; i++){
        cout << a[i] << ' ';
        
    }

    cout << endl;

    ArrayModification(a, arrayNum);

    cout << "Modified array contains: ";
    for ( int i = 0; i < arrayNum; i ++){
        cout << a[i] << ' ';

    }
    cout << endl;

    ElementModification(a[4]);
    cout << "value of the modified element is " << a[4]; 
    cout << endl;

    
}

void ArrayModification(int a[], int arrayNum){
    for( int j{0}; j < arrayNum; j++){
        a[j] *=2;
    }
}

void ElementModification(int e){
    e *=2; 
}