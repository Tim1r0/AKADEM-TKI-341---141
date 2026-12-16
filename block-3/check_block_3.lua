-- Проверка задания 3.1 (x от 0 до 0.8 с шагом 0.05)
print("=== Task 3.1 ===")
for i = 0, 16 do
    local x = i * 0.05
    local t = math.tan(x)
    local y = t - (t ^ 3) / 3.0 + (t ^ 5) / 5.0 - 1.0 / 3.0
    print(string.format("x = %.2f -> y = %.6f", x, y))
end

-- Проверка задания 3.2 (n = 3, e = 0.001)
print("\n=== Task 3.2 ===")
local function sum_n(n)
    local cur = 1.0
    local s = cur
    for k = 0, n - 1 do
        cur = cur * (-1.0 / ((2 * k + 1) * (2 * k + 2)))
        s = s + cur
    end
    return s
end

local function sum_eps(eps)
    local cur = 1.0
    local s = 0.0
    local k = 0
    while math.abs(cur) >= eps do
        s = s + cur
        cur = cur * (-1.0 / ((2 * k + 1) * (2 * k + 2)))
        k = k + 1
    end
    return s
end

print(string.format("n = 3 -> %.6f, e = 0.001 -> %.6f", sum_n(3), sum_eps(0.001)))
print(string.format("n = 4 -> %.6f, e = 0.00001 -> %.6f", sum_n(4), sum_eps(0.00001)))

-- Проверка задания 3.3 (x от 0.1 до 1.0 с шагом 0.1, eps = 1e-4)
print("\n=== Task 3.3 ===")
local eps3 = 1e-4
for i = 1, 10 do
    local x = i * 0.1
    local y = (math.exp(x) + math.exp(-x)) / 2.0
    local term = 1.0
    local s = 0.0
    local k = 0
    while math.abs(term) >= eps3 do
        s = s + term
        k = k + 1
        term = term * (x * x) / ((2 * k - 1) * (2 * k))
    end
    print(string.format("x = %.2f | y = %.6f | S = %.6f", x, y, s))
end