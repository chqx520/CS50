while True:
    try:
        height = int(input("Height: "))
        if height >= 1 and height <= 8:
                break
    except ValueError:
         print("Not interge")
         continue

for i in range(height):
    print(" " * (height - 1 - i), end="")
    print("#" * (i + 1), end="")
    print("  ", end="")
    print("#" * (i + 1))