-- Проверка задания 2.1
local days = { "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday" }
local months = {
    "January", "February", "March", "April", "May", "June",
    "July", "August", "September", "October", "November", "December"
}
print(string.format("Task 2.1 -> day(3) = %s, month(10) = %s", days[3], months[10]))

-- Проверка задания 2.2
local a = 20.3
local function calc_y(x)
    if x > 1.0 then
        return math.log(x + 1.0) / math.log(10.0)
    else
        return math.sin(2.0 * math.sqrt(math.abs(a * x)))
    end
end
print(string.format("Task 2.2 -> y(9.0) = %.6f, y(-1.0) = %.6f", calc_y(9.0), calc_y(-1.0)))

-- Проверка задания 2.3
local formulas = {
    [1] = "Triangle area: S = 0.5 * a * h",
    [2] = "Square area: S = a * a",
    [3] = "Rectangle area: S = a * b",
    [4] = "Rhombus area: S = 0.5 * d1 * d2",
    [5] = "Parallelogram area: S = a * h",
    [6] = "Trapeze area: S = 0.5 * (a + b) * h"
}
print("Task 2.3 -> figure(4): " .. formulas[4])