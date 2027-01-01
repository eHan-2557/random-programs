public class Bee{
    // public static final int[] row
    public static final int[] wingRow1 = {};
    public static final int[] wingRow2 = {0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,0,1,1,1,1};
    public static final int[] wingRow3 = {0,0,0,0,0,0,0,0,0,0,0,1,1,5,5,5,5,5,5,1,1,5,5,5,5,1};
    public static final int[] wingRow4 = {0,0,0,0,0,0,0,0,0,1,1,5,5,5,5,5,5,1,1,5,5,5,5,5,5,5,1};
    public static final int[] wingRow5 = {0,0,0,0,0,0,0,0,1,5,5,5,5,5,5,5,1,5,5,5,5,5,5,5,1,1};
    public static final int[] wingRow6 = {0,0,0,0,0,0,0,0,0,1,5,5,5,5,5,1,5,5,5,5,5,5,5,1};
    public static final int[] wingRow7 = {0,0,0,0,0,0,0,0,0,0,1,5,5,5,5,5,1,5,5,5,5,1,1,};
    public static final int[] wingRow8 = {0,0,0,0,0,0,0,0,0,0,0,1,5,5,5,1,5,5,5,5,1};
    public static final int[] bodyRow1 = {0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0};
    public static final int[] bodyRow2 = {0,0,1,2,2,2,2,2,2,3,3,3,3,2,2,2,2,3,3,3,3,2,2,2,2,3,3,3,1,1,1,0,0,0,0,0,0};
    public static final int[] bodyRow3 = {0,1,2,2,2,2,2,2,2,2,2,3,3,3,3,2,2,2,2,3,3,3,3,2,2,2,2,3,3,3,3,1,1,1,1,1,0};
    public static final int[] bodyRow4 = {1,2,2,2,2,2,2,2,2,2,2,2,2,3,3,3,3,2,2,2,2,3,3,3,3,2,2,2,2,3,3,3,3,3,3,3,1};
    public static final int[][] beeBackground = {
        wingRow1,
        wingRow2,
        wingRow3,
        wingRow4,
        wingRow5,
        wingRow6,
        wingRow7,
        wingRow8,
        bodyRow1,
        bodyRow2,
        bodyRow3,
        bodyRow4,
        bodyRow4,
        bodyRow3,
        bodyRow2,
        bodyRow1
    };
    public static final String[][] beeCharacters = {
        {"b"},
        {"b"},
        {"b"},
        {"b"},
        {"b"},
        {"b"},
        {"b"},
        {"b"},
        {"b"},
        {"b"},
        {"b"},
        {"b", "b", "b", "(", ".", "⁠\u275B", "\u1D17", "\u275B", ".", ")"},
    };
    public static void main(String[] args){
        Text.clear();
        Draw.draw(4, 1, beeBackground, beeCharacters);
        //draw(14, 1, beeBackground, beeCharacters);
        System.out.println("\nBee!");
    }
}