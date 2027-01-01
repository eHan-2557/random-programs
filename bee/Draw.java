public class Draw{
    public static final int[] backgroundColors = {
        0,
        Text.BLACK + Text.BACKGROUND + Text.BRIGHT,
        Text.YELLOW + Text.BACKGROUND,
        Text.BLACK + Text.BACKGROUND,
        Text.RED + Text.BACKGROUND,
        Text.WHITE + Text.BACKGROUND
    };
    public static void draw(int row, int col, int[][] background, String[][] characters){
        Text.reset();
        Text.hideCursor();
        Text.go(row,col);
        for(int i = 0; i < background.length; i++){
            for(int j = 0; j < background[i].length; j++){
                int bgColor = backgroundColors[background[i][j]];
                if(i >= characters.length || j >= characters[i].length || characters[i][j].equals("b")){
                    System.out.print(Text.colorize(" ", bgColor));
                }
                else if(characters[i][j].equals(".")){
                    System.out.print(Text.colorize(characters[i][j], bgColor, Text.RED));
                }
                else System.out.print(Text.colorize(characters[i][j], bgColor, Text.BLACK));
            }
            System.out.println();
        }
        Text.showCursor();
    }
}