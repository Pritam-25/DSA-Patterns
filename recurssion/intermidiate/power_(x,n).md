```cpp
class Solution {
public:
    double myPow(double x, int n) {
        long long power = n;  // Handles n == INT_MIN safely

        if (power < 0) {
            x = 1.0 / x;
            power = -power;
        }

        if (power == 0) return 1.0;

        if (power % 2 == 0) {          // Even exponent
            double half = myPow(x, power / 2);
            return half * half;
        } else {                       // Odd exponent
            return x * myPow(x, power - 1);
        }
    }
};
```

```cpp
class Solution {
public:
    double myPow(double x, int n) {
        long long power = n;  // avoids overflow when n == INT_MIN
        if (power < 0) {
            x = 1.0 / x;
            power = -power;
        }

        double result = 1.0;
        while (power > 0) {
            if (power & 1) result *= x; // power is odd: take one x out
            x *= x;                     // square the base
            power >>= 1;                // halve the exponent
        }
        return result;
    }
};
```