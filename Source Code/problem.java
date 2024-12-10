public class problem {
    public static void main(String[] args) {
        System.out.println(func1(5));
    }

    public static int func1(int n) {
        int x = 1;
        for (int i = 1; i <= n; i++) {
            x = 2 * x;
            System.out.println(x);
        }

        return x;
    }
}
