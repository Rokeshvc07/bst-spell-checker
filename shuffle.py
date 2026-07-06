import random

# Open your dictionary and read the words
with open('dictionary.txt', 'r') as file:
    words = file.readlines()

# Shuffle the list randomly!
random.shuffle(words)

# Overwrite the file with the shuffled, un-alphabetized words
with open('dictionary.txt', 'w') as file:
    file.writelines(words)

print("Dictionary successfully shuffled! The trap is destroyed.")