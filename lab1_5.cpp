// #include<iostream>
// #include<vector>
// #include "lab1.h"

// int main(){
//     std::vector<int> a(5);
//     std::vector<int> b(5);
//     for (size_t i = 0; i < a.size(); i++) std::cin>>a[i];
//     for (size_t i = 0; i < b.size(); i++) std::cin>>b[i];
    
//     for (size_t i = 0; i < a.size(); i++)
//     {
//         if (a[i]< 0)
//         {
//             size_t j = 0;
//             while (j< b.size() && b[j]<0) j++;
//             if (j>=b.size()) a[i] = 0;
//             else std::swap(a[i],b[j]);
//         }
        
//     }
//     for (size_t i = 0; i < b.size(); i++)
//     {
//         if (b[i]>0){
//             size_t j = 0;
//             while (j < b.size() && a[j]>0) j++;
//             if (j<b.size()) a[j]=b[i];
//             b[i]=0;
//         }
//     }
//     for (size_t i = 0; i < a.size(); i++)
//     {
//         std::cout<<a[i]<<' ';
//     }
//     std::cout<<std::endl;
//     for (size_t i = 0; i < b.size(); i++)
//     {
//         std::cout<<b[i]<<' ';
//     }
//     return 0;
// }