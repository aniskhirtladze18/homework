#include <iostream>
using namespace std;

int main(){
    int a[] = { 3, 1, 5, 7, 4};
    int length = 5;

    for( int i = 0; i < length ; i++){
        for (int j = 0; j < length -1 ; j++)
        {
            if( a[j] > a[j+1]){
                int temp = a[j];
                a[j] = a[j+1];
                a[j+1] = temp;

            }
        }
        
    }

    for(int i =0; i < length; i ++){
        cout << a[i] << ' ';

    }

    cout << endl<< endl;
}