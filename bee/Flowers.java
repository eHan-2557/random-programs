public class Flowers{
    public static final int[][] flowerBackground = {
        {0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,4,4,4,0,0,0},
        {0,0,0,0,0,0,0,4,0,0},
        {0,0,0,0,0,0,0,4,0,0},
        {0,0,0,0,0,0,4,0,0,0},
        {0,0,0,0,4,4,0,0,0,0}
    };
    public static final String[][] flowerCharacters = new String[0][0];
    public static void main(String[] args){
        Text.clear();
        Text.go(2,1);
        Draw.draw(3,1,flowerBackground,flowerCharacters);
        System.out.println("\nflowers.");
    }
}