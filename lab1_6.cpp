// #include<iostream>

// int main(){
//     long double x0,x,dx;
//     long double a,b,c;
//     std::cin>>x0>>x>>dx>>a>>b>>c;
//     long long A = static_cast<long long>(a);
//     long long B = static_cast<long long>(b);
//     long long C = static_cast<long long>(c);
//     bool decimal = ((A | B) & (A | C)) != 0;
//     long double f; 

//     for (long long i = x0; i <= x; i+= dx)
//     {
//         bool valid = 1;
       
//         if (i < 0 && b != 0) {
//             f = a * i * i + b;
//         } else if (i > 0 && b == 0) {
//             if (i - c == 0) valid = 0;
//             else f = (i - a) / (i - c);
//         } else {
//             if (c == 0) valid = 0;
//             else f = i / c;
//         }
//         if (valid)
//         {         
//             if (decimal)
//             {
//                 std::cout<<f+0.0;
//             } else{
//                 std::cout<<static_cast<long long>(f+0.0);
//             }
//         }
//         std::cout<<std::endl;
//     }
//     return 0;
// }