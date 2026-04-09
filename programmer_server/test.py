# test_binary_parse.py
binary_inputs = ["00000000", "00000001", "00000010", "00000101", "11111111"]

for s in binary_inputs:
    value = int(s, 2)  # parse binary string to integer
    print(f"Binary string: {s} -> Integer: {value}")
