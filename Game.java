import javax.swing.*;
import java.awt.*;
import java.awt.event.*;
import java.util.Random;


class Game {
    private int targetNumber;

    
    public Game() {
        Random random = new Random();
        targetNumber = random.nextInt(100) + 1; 
    }


    public String checkGuess(int guess) {
        if (guess < targetNumber) {
            return "너무 작아요!";
        } else if (guess > targetNumber) {
            return "너무 커요!";
        } else {
            return "정답! 게임 끝!";
        }
    }
}