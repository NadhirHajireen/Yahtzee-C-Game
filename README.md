# Yahtzee Console Game (C Language)

A simple, strategic console-based implementation of the classic **Yahtzee** dice game. This project features a full 13-round game where you can test your luck and strategy against a basic AI opponent [cite: 7, 14].

---

## 🎮 How to Play

* **The Goal**: Score the highest total points over 13 rounds to win [cite: 14, 31].
* **Rolling**: You get five dice and can roll them up to three times per turn (initial roll + two rerolls) [cite: 11, 18].
* **Keeping Dice**: After each roll, you decide which dice to "keep" and which ones to roll again [cite: 12, 16].
* **Scoring**: After your rolls, you must pick a scoring category like matching numbers, a Full House, or Straights [cite: 34, 35]. 
* **Strategy Warning**: Be careful—if you choose an inappropriate category for your dice, you will receive zero points for that category [cite: 36].

---

## 🤖 AI Opponent

I've included a built-in AI to play against [cite: 7]. 
* **The Strategy**: The AI isn't just picking randomly; it specifically looks for high-value dice like **5s and 6s** to keep [cite: 13, 22].
* **Dynamic Moves**: If it doesn't have high-value dice, it rerolls everything to try and land a better combination [cite: 23, 46].
* **Challenge**: This logic makes the computer a much more reasonable and strategic opponent than just using random moves [cite: 24, 47].

---

## 💻 Technical Highlights

* **True Randomness**: I used `srand(time(0))` to seed the generator, ensuring the dice rolls are different every time you run the game [cite: 42].
* **Logic-Heavy Scoring**: Implementing the logic for complex hands like the **Full House** and **Straights** was a major challenge, but I built a functional system to handle them all [cite: 49, 50, 58].
* **User Experience**: I focused on clear prompt messages and smooth interaction to keep the gameplay engaging [cite: 54, 56].

---

## 📂 Project Structure

* `Code.c`: The main source code containing the game logic, AI, and scoring systems [cite: 64].
* `Yahtzee Game Report.pdf`: The full project documentation and report [cite: 66].

---
*Created by Nadeer Hajireen* [cite: 2]
