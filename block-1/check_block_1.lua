-- Проверка задания 1.1
local x, y, z = 0.2, 0.004, 1.1
local a = (math.sin((x * x + z) ^ 2)) ^ 3 - math.sqrt(x / y)
local b = (x * x) / z + math.cos((x + y) ^ 3)
print(string.format("Task 1.1 -> a = %.6f, b = %.6f", a, b))

-- Проверка задания 1.2 (alpha = 1.0 рад, R = 5.0)
local alpha, R = 1.0, 5.0
local r = R * math.sin(alpha)
local l = 2.0 * R * math.cos(alpha / 2.0)
local h = 2.0 * R * (math.cos(alpha / 2.0) ^ 2)
local V = (1.0 / 3.0) * math.pi * r * r * h
local S_total = math.pi * r * (l + r)
print(string.format("Task 1.2 -> V = %.6f, S = %.6f", V, S_total))

-- Проверка задания 1.3 (F = 2.5 кН, A = 10 МДж)
local F, A = 2.5, 10.0
local S = (A * 1000.0) / F
print(string.format("Task 1.3 -> S = %.6f m", S))