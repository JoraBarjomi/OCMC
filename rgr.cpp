#include <algorithm>
#include <armadillo>
#include <array>
#include <bitset>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "Random.h"
#include "matplotlibcpp.h"

namespace plt = matplotlibcpp;
using namespace std;
using namespace arma;

#define PLOT_MODE

/*
1. Введите с клавиатуры ваши имя и фамилию латиницей.
*/
std::string getName() {
  std::cout << "Введите ФИО: ";
  std::string name;
  std::getline(std::cin, name);
  return name;
}

/*
2. Сформируйте битовую последовательность, состоящую из L
битов, кодирующих ваши имя и фамилию латинице ASCII-символов.
Результат: массив нулей и единиц с данными и разработанный ASCII-кодер.
Визуализируйте последовательность на графике.
*/
std::vector<int> genBits(const std::string& s) {
  std::vector<int> bits;
  for (char c : s) {
    std::bitset<8> bitsChar(static_cast<uint8_t>(c));
    for (int i = 7; i >= 0; i--) {
      bits.push_back(bitsChar[i]);
    }
  }
  return bits;
}

/*
3. Вычислите CRC длиной M бит для данной последовательности,
используя входные данные для своего варианта из работы №5 и добавьте к
битовой последовательности. Результат: CRC-генератор и выведенный в
терминал CRC.
*/
// Вариант 24 G = x^7 + x^5 + x^4 + x^3 + x^2
const inline std::vector<int> mask{1, 0, 1, 1, 1, 1, 0, 0};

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
                         std::vector<int> payload) {
  for (size_t i = 0; i < mask.size() - 1; i++) payload.push_back(0);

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

void checkSequence(const std::vector<int>& mask, const std::vector<int>& bits,
                   const std::vector<int> ost) {
  std::vector<int> packet(bits.begin(), bits.end());

  std::cout << "CRC:\n";
  for (size_t i = 0; i < size(ost); i++) std::cout << ost[i] << " ";

  packet.insert(packet.end(), ost.begin(), ost.end());

  std::cout << "\nCRC " << " check: "
            << ((crcCheck(mask, packet)) ? "Ошибок нет\n"
                                         : "Обнаружена ошибка\n");
}

/*
4. Для того, чтобы приемник смог корректно принимать такой сигнал
и находить моменты начала, нужно реализовать синхронизацию. Для этого
перед отправкой полученной последовательности добавьте последовательность
Голда, которую вы реализовывали в работе №4, длиной G-бит.
Результат: функция генерации последовательности Голда и массив с
битами данных, CRC и синхронизации. Визуализируйте последовательность
на графике.
*/

// x = 24 y = 31
// x = 11000 y = 11111
std::vector<int> x{1, 1, 0, 0, 0};
std::vector<int> y{1, 1, 1, 1, 1};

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

std::vector<int> genGoldBitsRx(std::vector<int> x) {
  std::vector<int> out = x;
  for (size_t j = 0; j < x.size(); j++) {
    if (out[j] == 0) out[j] = -1;
  }
  return out;
}

/*
5. Преобразуйте биты с данными во временные отсчеты сигналов,
так чтобы на каждый бит приходилось N-отсчетов. Результат: массив длиной
Nx(L+M+G) нулей и единиц – но это уже временные отсчеты сигнала (пример
амплитудной модуляции). Визуализируйте последовательность на графике.
*/
std::vector<int> upsamplingBits(const std::vector<int>& bits, int N) {
  std::vector<int> samples(bits.size() * N);
  for (size_t i = 0; i < bits.size(); i++) {
    for (size_t j = 0; j < N; j++) {
      samples[i * N + j] = bits[i];
    }
  }

  return samples;
}

/*
8. Реализуйте функцию корреляционного приема и определите, начиная
с какого отсчета (семпла) начинается синхросигнал в полученном
массиве, удалите лишние биты до этого массива, выведите значение
в терминал. Результат: функция корреляционного приемника.
*/
double correlationBits(const std::vector<int>& x,
                       const std::vector<double>& y) {
  double sum = 0.0;
  for (size_t i = 0; i < x.size(); i++) {
    sum += x[i] * y[i];
  }
  return sum;
}

size_t syncGold(const std::vector<double>& signal,
                const std::vector<int>& goldBits, int n) {
  auto gold = upsamplingBits(genGoldBitsRx(goldBits), n);

  size_t idx = 0;
  double maxi = 0.0;
  for (size_t i = 0; i <= signal.size() - gold.size(); i++) {
    auto s = std::vector(signal.begin() + i, signal.begin() + i + gold.size());
    auto res = correlationBits(gold, s);
    if (maxi < res) {
      maxi = res;
      idx = i;
    }
  }
  return idx;
}

/*
9. Зная длительность в отсчетах N каждого символа, разберите
оставшиеся символы. Накапливайте по N отсчетов и сравнивайте их
с пороговым значением P (подумайте, какое значение порога следует
выбрать, чтобы интерпретировать полученные семплы нулями или
единицами). Напишите функцию, которая будет принимать решение
по каждым N отсчетам – 0 передавался или 1, на выходе которой
должно быть (L+M+G) битов данных. Лишние отсчеты можно
отбросить.
*/
std::vector<int> demodulateSignal(const std::vector<double>& signal,
                                  size_t bitsSize, size_t n) {
  std::vector<int> v;
  for (size_t i = 0; i < bitsSize; i++) {
    double sum = 0.0;
    for (size_t j = 0; j < n; j++) {
      if (i * n + j < signal.size()) {
        sum += signal[i * n + j];
      }
    }
    auto avgSum = sum / static_cast<double>(n);
    auto bit = avgSum > 0.5 ? 1 : 0;
    v.push_back(bit);
  }
  return v;
}

/*
10. Удалите из полученного массива G-бит последовательности
синхронизации.
*/
std::vector<int> removeSync(const std::vector<int>& bits, size_t syncLen) {
  std::vector<int> rawBits(bits.begin() + syncLen, bits.end());
  return rawBits;
}

/*
12. Если ошибок в данных нет, то удалит биты CRC и оставшиеся
данные подайте на ASCII-декодер, чтобы восстановить посимвольно
текст. Выведите результат на экран.
*/
std::vector<int> removeCrc(const std::vector<int>& bits, size_t crcLen) {
  std::vector<int> rawBits(bits.begin(), bits.end() - crcLen);
  return rawBits;
}

std::string askiiDecoder(const std::vector<int>& bits) {
  std::string str;

  for (size_t i = 0; i + 8 <= bits.size(); i += 8) {
    std::bitset<8> byte;
    for (size_t j = 0; j < 8; j++) {
      byte[7 - j] = bits[i + j];
    }
    str += static_cast<char>(byte.to_ulong());
  }
  return str;
}

/*
13. Визуализируйте спектр передаваемого и принимаемого
(зашумленного) сигналов. Измените длительность символа,
уменьшите ее в два раза и увеличьте тоже вдвое. Выведите на одном
графике спектры всех трех сигналов (с короткими, средними и
длинными символами).
*/
std::vector<double> getSpectr(const arma::vec& sig, size_t n) {
  arma::vec spectr = arma::abs(arma::fft(sig, n)) / sig.n_elem;
  spectr = arma::shift(spectr, n / 2);
  return arma::conv_to<std::vector<double>>::from(spectr);
}

int main() {
  plt::backend("TkAgg");
  arma::arma_rng::set_seed_random();

  std::vector<int> nameBits = genBits(getName());
#ifdef PLOT_MODE
  plt::plot(nameBits, {{"drawstyle", "steps-post"}});
  plt::show();
#endif

  std::vector<int> crcBits = calcOst(mask, nameBits);
  std::vector<int> goldBits = genGoldBits(x, y);

  checkSequence(mask, nameBits, crcBits);

  std::vector<int> bits;
  bits.reserve(goldBits.size() + nameBits.size() + crcBits.size());
  bits.insert(bits.end(), goldBits.begin(), goldBits.end());
  bits.insert(bits.end(), nameBits.begin(), nameBits.end());
  bits.insert(bits.end(), crcBits.begin(), crcBits.end());
#ifdef PLOT_MODE
  plt::plot(bits, {{"drawstyle", "steps-post"}});
  plt::show();
#endif

  auto samples = upsamplingBits(bits, 10);
#ifdef PLOT_MODE
  plt::plot(samples, {{"drawstyle", "steps-post"}});
  plt::show();
#endif

  /*
  6. Создайте нулевой массив длиной 2хNx(L+M+G). Введите с
  клавиатуры число от 0 до Nx(L+M+G) и в соответствие с введенным
  значением вставьте в него массив значений из п.5. Результат – массив Signal –
  визуализируйте на графике.
  */
  std::cout << "Введите nx: ";
  int nx;
  std::cin >> nx;
  if (nx < 0) nx = 0;
  if (nx > samples.size()) nx = samples.size();
  std::vector<int> signal(samples.size() * 2, 0);
  for (size_t i = 0; i < samples.size(); i++) {
    signal[nx + i] = samples[i];
  }
#ifdef PLOT_MODE
  plt::plot(signal, {{"drawstyle", "steps-post"}});
  plt::show();
#endif

  std::cout << "Введите sigma: ";
  float sigma = 0.0f;
  std::cin >> sigma;

  arma::vec noise = arma::randn(signal.size()) * sigma;
  arma::vec signalArma = arma::conv_to<arma::vec>::from(signal);
  arma::vec rxS = signalArma + noise;
  std::vector<double> rxSignal(rxS.begin(), rxS.end());
#ifdef PLOT_MODE
  plt::plot(rxSignal);
  plt::show();
#endif

  auto idx = syncGold(rxSignal, goldBits, 10);
  std::cout << "Синхросигнал на " << idx << '\n';
  rxSignal.erase(rxSignal.begin(), rxSignal.begin() + idx);
#ifdef PLOT_MODE
  plt::plot(rxSignal);
  plt::show();
#endif

  auto bitsDemod = demodulateSignal(rxSignal, bits.size(), 10.0);
#ifdef PLOT_MODE
  plt::plot(bitsDemod, {{"drawstyle", "steps-post"}});
  plt::show();
#endif

  auto bitsWithoutSync = removeSync(bitsDemod, goldBits.size());
#ifdef PLOT_MODE
  plt::plot(bitsWithoutSync, {{"drawstyle", "steps-post"}});
  plt::show();
#endif

  /*
  11. Проверьте корректность приема бит, посчитав CRC. Выведите в
  терминал информацию о факте наличия или отсутствия ошибки.
  */
  if (crcCheck(mask, bitsWithoutSync)) {
    std::cout << "Прием CRC check: Ошибок нет\n";
  } else {
    std::cout << "Прием CRC check: Обнаружена ошибка\n";
  }

  /*
  12.
  */
  auto rawBits = removeCrc(bitsWithoutSync, crcBits.size());
  auto str = askiiDecoder(rawBits);
  std::cout << "Декодированная строка: " << str << "\n";

  /*
  13.
  */
  auto tx =
      getSpectr(arma::conv_to<arma::vec>::from(signalArma), signalArma.n_elem);
  auto rx = getSpectr(arma::conv_to<arma::vec>::from(rxS), signalArma.n_elem);

#ifdef PLOT_MODE
  plt::named_plot("TX", tx);
  plt::named_plot("RX", rx);
  plt::legend();
  plt::show();
#endif

  auto s1 = getSpectr(arma::conv_to<arma::vec>::from(upsamplingBits(bits, 5)),
                      bits.size() * 20);
  auto s2 = getSpectr(arma::conv_to<arma::vec>::from(upsamplingBits(bits, 10)),
                      bits.size() * 20);
  auto s3 = getSpectr(arma::conv_to<arma::vec>::from(upsamplingBits(bits, 20)),
                      bits.size() * 20);

#ifdef PLOT_MODE
  plt::named_plot("SPS=5", s1);
  plt::named_plot("SPS=10", s2);
  plt::named_plot("SPS=20", s3);
  plt::legend();
  plt::show();
#endif

  /*
  Доп. График зависимости BER & BLER(no crc) от Сигмы.
  */
  std::vector<int> res;
  std::vector<double> sigmas, ber, bler;
  for (size_t i = 0; i < 50; i += 2) {
    sigmas.push_back(i * 0.1);
  }

  auto times = 50;

  for (auto sigma : sigmas) {
    size_t totalBitErr = 0;
    size_t totalBlockErr = 0;

    for (size_t i = 0; i < times; i++) {
      arma::vec signalBase = arma::conv_to<arma::vec>::from(signal);

      arma::vec noise = arma::randn(signalBase.size()) * sigma;
      arma::vec rxS = signalBase + noise;

      std::vector<double> rxSignal(rxS.begin(), rxS.end());
      idx = syncGold(rxSignal, goldBits, 10);
      rxSignal.erase(rxSignal.begin(), rxSignal.begin() + idx);

      auto demod = demodulateSignal(rxSignal, bits.size(), 10.0);
      auto noSync = removeSync(demod, goldBits.size());
      auto rxData = removeCrc(noSync, crcBits.size());

      auto bitError = 0.0;
      for (size_t i = 0; i < rxData.size(); i++) {
        if (rxData[i] != nameBits[i]) bitError++;
      }

      totalBitErr += bitError;
      if (bitError > 0) totalBlockErr++;
    }
    ber.push_back(static_cast<double>(totalBitErr) / (times * nameBits.size()));
    bler.push_back(static_cast<double>(totalBlockErr) / times);
  }

#ifdef PLOT_MODE
  plt::named_plot("BER", sigmas, ber);
  plt::named_plot("BLER", sigmas, bler);
  plt::legend();
  plt::show();
#endif

  return 0;
}