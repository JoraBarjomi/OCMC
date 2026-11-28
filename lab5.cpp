#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>

bool crcCheck(const std::vector<int>& mask, const std::vector<int>& payload) {
  size_t lenPayload = size(payload);
  size_t lenMask = size(mask);

  std::vector<int> tmp(payload.begin(), payload.begin() + lenMask);

  for (size_t h = lenMask; h <= lenPayload; h++) {
    if (tmp[0] == 1) {
      for (size_t j = 0; j < lenMask; j++) {
        tmp[j] = tmp[j] ^ mask[j];
      }
    }
    if (h < lenPayload) {
      for (size_t i = 0; i < lenMask - 1; i++) {
        tmp[i] = tmp[i + 1];
      }
      tmp[lenMask - 1] = payload[h];
    }
  }
  for (auto bit : tmp)
    if (bit != 0) return false;
  return true;
}

std::vector<int> calcOst(const std::vector<int>& mask,
                         const std::vector<int>& payload) {
  size_t lenPayload = size(payload);
  size_t lenMask = size(mask);

  std::vector<int> tmp(payload.begin(), payload.begin() + lenMask);

  for (size_t h = lenMask; h <= lenPayload; h++) {
    if (tmp[0] == 1) {
      for (size_t j = 0; j < lenMask; j++) {
        tmp[j] = tmp[j] ^ mask[j];
      }
    }
    if (h < lenPayload) {
      for (size_t i = 0; i < lenMask - 1; i++) {
        tmp[i] = tmp[i + 1];
      }
      tmp[lenMask - 1] = payload[h];
    }
  }
  return std::vector<int>(tmp.begin() + 1, tmp.end());
}

void checkSequence(const std::vector<int>& mask, int n, bool isBadFrame) {
  std::vector<int> bits(n);
  for (size_t i = 0; i < n; i++) bits[i] = std::rand() % 2;

  std::vector<int> packet(bits.begin(), bits.end());

  for (size_t i = 0; i < size(mask) - 1; i++) bits.push_back(0);

  std::vector<int> ost = calcOst(mask, bits);

  std::cout << "CRC:\n";
  for (size_t i = 0; i < size(ost); i++) std::cout << ost[i] << " ";

  packet.insert(packet.end(), ost.begin(), ost.end());

  if (isBadFrame) {
    int detected = 0, missed = 0;
    for (size_t i = 0; i < size(packet); i++) {
      packet[i] = packet[i] ^ 1;
      if (!crcCheck(mask, packet))
        detected++;
      else
        missed++;
      packet[i] = packet[i] ^ 1;
    }
    std::cout << "Ошибок обнаружено: " << detected
              << " Ошибок пропущено: " << missed << '\n';
  } else {
    std::cout << "\nCRC " << n << " check: "
              << ((crcCheck(mask, packet)) ? "Ошибок нет\n"
                                           : "Обнаружена ошибка\n");
  }
}

int main() {
  std::srand(std::time(nullptr));

  // Вариант 24 G = x^7 + x^5 + x^4 + x^3 + x^2
  std::vector<int> mask{1, 0, 1, 1, 1, 1, 0, 0};

  // я 24
  constexpr int N{44};

  checkSequence(mask, N, false);

  checkSequence(mask, 250, false);

  checkSequence(mask, 250, true);

  return 0;
}