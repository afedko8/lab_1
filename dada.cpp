#include<iostream>
#include<vector>
using namespace std;

int main(){
    float f= 0.0f;
    for (size_t i = 0; i < 1e9; i++)
    {
        f+=0.1;
        if (i==1e6 || i==1e8)
        {
            std::cout<< f << ' ' ;
        }
    }
    
    return 0;
}