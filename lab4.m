% 1. Начальные состояния регистров
x = [1 1 0 0 0];
y = [1 1 1 1 1];

x2 = [1 1 0 0 1];
y2 = [1 1 0 1 0];

% Генерация первой последовательности
bits = genGoldBits(x, y);
fprintf('Последовательность 1:\n');
fprintf('%d ', bits);
fprintf('\n\n');

% 2. Автокорреляция
N = length(bits);
lags = 0:(N - 1);
autocorrValues = zeros(1, N);

fprintf('Сдвиг\tАвтокорреляция\n');
for i = 0:(N - 1)
    bitsShifted = circleShiftBits(bits, i);
    res = correlationBits(bits, bitsShifted);
    autocorrValues(i + 1) = res;
    fprintf('%d\t\t%.6f\n', i, res);
end
fprintf('\n');

% 1. график Автокорреляция
figure('Name', 'График 1: Автокорреляция', 'NumberTitle', 'off', ...
       'Color', 'w', 'Position', [100, 300, 600, 400]);
stem(lags, autocorrValues, 'filled', 'LineWidth', 1.5, 'MarkerSize', 6);
grid on;
title('Функция автокорреляции последовательности Голда (N = 31)');
xlabel('Величина задержки (lag), бит');
ylabel('Значение автокорреляции');
xlim([-0.5, N - 0.5]);
ylim([-0.5, 1.1]);

% 3. Генерация второй последовательности
bits2 = genGoldBits(x2, y2);
fprintf('Последовательность 2:\n');
fprintf('%d ', bits2);
fprintf('\n\n');

% 4. Взаимная корреляция bits и bits2
crosscorrValues = zeros(1, N);

fprintf('Сдвиг\tВзаимная корреляция\n');
for i = 0:(N - 1)
    bitsShifted2 = circleShiftBits(bits2, i);
    res = correlationBits(bits, bitsShifted2);
    crosscorrValues(i + 1) = res;
    fprintf('%d\t\t%.6f\n', i, res);
end

% 2. график Взаимная корреляция
figure('Name', 'График 2: Взаимная корреляция', 'NumberTitle', 'off', ...
       'Color', 'w', 'Position', [730, 300, 600, 400]);
stem(lags, crosscorrValues, 'filled', 'Color', [0.85 0.33 0.1], 'LineWidth', 1.5, 'MarkerSize', 6);
grid on;
title('Функция взаимной корреляции двух последовательностей Голда (N = 31)');
xlabel('Величина задержки (lag), бит');
ylabel('Значение взаимной корреляции');
xlim([-0.5, N - 0.5]);
ylim([-0.5, 1.1]);


function out = genGoldBits(x, y)
    N = 2^5 - 1;
    out = zeros(1, N);
    for j = 1:N
        out(j) = xor(x(5), y(5));
        tempX = xor(x(4), x(5));
        tempY = xor(y(2), y(5));
        
        x(2:5) = x(1:4);
        y(2:5) = y(1:4);
        
        x(1) = tempX;
        y(1) = tempY;
    end
end

function shifted = circleShiftBits(bits, n)
    shifted = circshift(bits, n);
end

function corrVal = correlationBits(x, y)
    c = sum(x == y);
    m = sum(x ~= y);
    corrVal = (1 / 31) * (c - m);
end
