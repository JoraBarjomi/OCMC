#include <cmath>
#include <iostream>
#include <vector>

std::vector<int> genGoldBits(std::vector<int> x, std::vector<int> y) {
  std::vector<int> out(31);
  for (size_t j = 0; j < std::pow(2, 5) - 1; j++) {
    out[j] = x[4] ^ y[4];
    int tempX = x[3] ^ x[4];
    int tempY = y[1] ^ y[4];

    for (size_t i = 4; i > 0; i--) {
      x[i] = x[i - 1];
      y[i] = y[i - 1];
    }
    x[0] = tempX;
    y[0] = tempY;
  }
  return out;
}

void circleSwiftBits(std::vector<int>& bits, int n) {
  for (int j = 0; j < n; j++) {
    auto last = bits[size(bits) - 1];
    for (int i = size(bits) - 1; i > 0; i--) {
      bits[i] = bits[i - 1];
    }
    bits[0] = last;
  }
}

float correlationBits(const std::vector<int>& x, const std::vector<int>& y) {
  int c = 0;
  int m = 0;
  for (size_t i = 0; i < size(x); i++) {
    if (x[i] == y[i])
      c++;
    else
      m++;
  }
  return 1.0 / 31.0 * float(c - m);
}

// x = 24 y = 31
// x = 11000 y = 11111
std::vector<int> x{1, 1, 0, 0, 0};
std::vector<int> y{1, 1, 1, 1, 1};

// x = 24 + 1 y = 31 - 5
// x = 11001 y = 11010
std::vector<int> x2{1, 1, 0, 0, 1};
std::vector<int> y2{1, 1, 0, 1, 0};

int main() {
  auto bits = genGoldBits(x, y);

  for (size_t i = 0; i < size(bits); i++) {
    std::cout << bits[i] << " ";
  }
  std::cout << std::endl;

  // 2 автокорреляция итд итп
  auto bitsSwifted = bits;

  std::cout << "Сдвиг\tВзаимная корреляция\n";
  for (size_t i = 0; i < size(bitsSwifted); i++) {
    if (i > 0) circleSwiftBits(bitsSwifted, i);
    auto res = correlationBits(bits, bitsSwifted);
    std::cout << i << "\t   " << res << '\n';
    bitsSwifted = bits;
  }

  // 3
  auto bits2 = genGoldBits(x2, y2);

  for (size_t i = 0; i < size(bits); i++) {
    std::cout << bits[i] << " ";
  }
  std::cout << std::endl;

  // 4
  auto bitsSwifted2 = bits2;
  std::cout << "Сдвиг\tВзаимная корреляция\n";
  for (size_t i = 0; i < size(bitsSwifted2); i++) {
    if (i > 0) circleSwiftBits(bitsSwifted2, i);
    auto res = correlationBits(bits, bitsSwifted2);
    std::cout << i << "\t   " << res << '\n';
    bitsSwifted2 = bits2;
  }

  return 0;
}