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

s1 = 2*bits  - 1;
s2 = 2*bits2 - 1;

% автокорреляция и график
[r, lg] = xcorr(s1);
figure('Name', 'Автокорреляция', 'Color', 'w');
stem(lg, r / N, 'filled'); grid on;
title('Автокорреляция последовательности Голда');
xlabel('Величина задержки, бит'); ylabel('R');

r12 = xcorr(s1, s2);
acf = autocorr(bits, 'NumLags', N - 1);

autoCirc  = (r(N:end)   + [0, r(1:N-1)])   / N;
crossCirc = (r12(N:end) + [0, r12(1:N-1)]) / N;
fprintf('Макс. отличие xcorr от своей (авто): %.2e\n',   max(abs(autoCirc  - autocorrValues)));
fprintf('Макс. отличие xcorr от своей (взаимн.): %.2e\n', max(abs(crossCirc - crosscorrValues)));
fprintf('\nСдвиг\tсвоя\t\tautocorr\n');
fprintf('%d\t%.4f\t\t%.4f\n', [lags; autocorrValues; acf(:)']);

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