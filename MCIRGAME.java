/*
 * @user zobayer
 * @task MCIRGAME
 * @algo math, combinatorics
 */

import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.math.BigInteger;

class MCIRGAME {
    public static void main(String[] args) throws Exception {
        BigInteger[] ans = new BigInteger[151];
        String s;
        ans[0] = BigInteger.ONE;
        ans[1] = BigInteger.ONE;
        for(int i = 2; i <= 150; i++) {
            ans[i] = ans[i-1].multiply(BigInteger.valueOf(4*i-2)).divide(BigInteger.valueOf(i+1));
        }
        BufferedReader in = new BufferedReader(new InputStreamReader(System.in));
        while((s = in.readLine()) != null) {
            int n = Integer.parseInt(s);
            if(n < 1) break;
            System.out.println(ans[n]);
        }
    }
}