class Solution {
public:
  bool isPalindrome(int x) {
    if (x < 0) {
      return false;
    }

    int original = x;
    long long invertido = 0;
    while (x > 0) {
      int ultimoDigito = x % 10;
      invertido = (invertido * 10) + ultimoDigito;
      x /= 10;
    }
    if (original == invertido) {
      return true;
    } else {
      return false;
    }
  }
};