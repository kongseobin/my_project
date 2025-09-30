import javax.swing.*;
import java.awt.*;
import java.awt.event.*;
import java.util.Random;

public class GUI extends JFrame {
    private Game game; 
    private JTextField inputField;
    private JLabel resultLabel;

    public GUI() {
        
        game = new Game();

        
        setTitle("랜덤 숫자 맞추기 게임");
        setSize(300, 200);
        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        setLayout(new FlowLayout());

       
        getContentPane().setBackground(Color.GREEN);

        
        JLabel instructionLabel = new JLabel("1부터 100까지 숫자를 입력하세요!");
        inputField = new JTextField(10);
        resultLabel = new JLabel("");

       
        JButton checkButton = new JButton("확인");

        
        checkButton.addActionListener(new ActionListener() {
            
            public void actionPerformed(ActionEvent e) {
               
                int guess = Integer.parseInt(inputField.getText());
                
                String result = game.checkGuess(guess);
                resultLabel.setText(result);
               
            }
        });

        
        add(instructionLabel);
        add(inputField);
        add(checkButton);
        add(resultLabel);
    }

    public static void main(String[] args) {
        GUI window = new GUI();
        window.setVisible(true);
    }
}