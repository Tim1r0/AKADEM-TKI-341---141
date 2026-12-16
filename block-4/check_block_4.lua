local function fmt(arr)
    local t = {}
    for i = 1, #arr do t[i] = tostring(arr[i]) end
    return table.concat(t, " ")
end

-- Проверка задания 4.1: [5, 8, -3, -7, 10]
print("=== Task 4.1 ===")
local a1 = { 5, 8, -3, -7, 10 }
local min_i = 1
for i = 2, #a1 do
    if a1[i] < a1[min_i] then min_i = i end
end
local t1 = { table.unpack(a1) }
t1[min_i] = a1[math.floor(#a1 / 2) + 1]
local idx = {}
local pairs_cnt = 0
for i = 2, #a1 do
    if a1[i] > a1[i - 1] then idx[#idx + 1] = i - 1 end
    if a1[i] * a1[i - 1] > 0 then pairs_cnt = pairs_cnt + 1 end
end
print("Task 1: " .. fmt(t1))
print("Task 2 (0-based): " .. fmt(idx))
print("Task 3: " .. (pairs_cnt >= 2 and "Yes" or "No"))

-- Проверка задания 4.2: [15, 4, -9, 2, 6]
print("\n=== Task 4.2 ===")
local c2 = { 15, 4, -9, 2, 6 }
local t2_1 = { table.unpack(c2) }
local min_pos = nil
for i = 1, #t2_1 do
    if t2_1[i] > 0 and (min_pos == nil or t2_1[i] < t2_1[min_pos]) then
        min_pos = i
    end
end
if min_pos then t2_1[min_pos] = t2_1[#t2_1] end

local t2_2 = {}
for i = 1, #c2 do
    local last = math.abs(c2[i]) % 10
    if not (last % 2 ~= 0 and c2[i] % 3 == 0) then
        t2_2[#t2_2 + 1] = c2[i]
    end
end

local t2_3 = {}
for i = 1, #c2 do
    local idx0 = i - 1
    t2_3[i] = (c2[i] % 2 == 0) and (c2[i] + idx0) or (c2[i] - idx0)
end
print("Task 1: " .. fmt(t2_1))
print("Task 2: " .. fmt(t2_2))
print("Task 3: " .. fmt(t2_3))

-- Проверка задания 4.3: матрица 3x3
print("\n=== Task 4.3 ===")
local m = {
    { 1, 2, 3 },
    { 4, -9, 5 },
    { 0, 9, 1 }
}
local m1 = { { 1, 2, 3 }, { 4, -9, 5 }, { 0, 9, 1 } }
for j = 1, 3 do
    local max_r = 1
    for i = 2, 3 do
        if m1[i][j] > m1[max_r][j] then max_r = i end
    end
    m1[max_r][j] = 0
end
print("Task 1:")
for i = 1, #m1 do print(fmt(m1[i])) end

local max_abs = 0
for i = 1, #m do
    for j = 1, 3 do
        if math.abs(m[i][j]) > max_abs then max_abs = math.abs(m[i][j]) end
    end
end
print("Task 2:")
for i = 1, #m do
    print(fmt(m[i]))
    local hit = false
    for j = 1, 3 do
        if math.abs(m[i][j]) == max_abs then hit = true end
    end
    if hit then print(fmt(m[1])) end
end