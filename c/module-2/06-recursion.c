/* 2.9  Recursion: a base case, a smaller subproblem, and the call stack. */
#include <stdio.h>

long factorial(int n)
{
    if (n <= 1) return 1;             /* base case */
    return n * factorial(n - 1);      /* smaller subproblem */
}

long fib(int n)
{
    if (n < 2) return n;
    return fib(n - 1) + fib(n - 2);   /* exponential: two calls per level */
}

/* Depth counter, to show the stack growing. */
int depth = 0, maxDepth = 0;

long factorialTraced(int n)
{
    depth++;
    if (depth > maxDepth) maxDepth = depth;
    long r = (n <= 1) ? 1 : n * factorialTraced(n - 1);
    depth--;
    return r;
}

int main(void)
{
    printf("5! = %ld\n", factorial(5));
    printf("fib(10) = %ld\n", fib(10));

    factorialTraced(6);
    printf("factorial(6) used a stack %d frames deep\n", maxDepth);
    return 0;
}
