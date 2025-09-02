#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SIZE 309
#define KARATSUBA_THRESHOLD 10

typedef struct {
    char s[SIZE];
    int sign;
} bigint;

// Helper function to create a bigint from string
bigint createBigint(const char *str) {
    bigint num;
    memset(num.s, 0, SIZE);
    strcpy(num.s, str);
    num.sign = 1;
    return num;
}

// Helper function to pad string with leading zeros
void padWithZeros(char *str, int targetLen) {
    int len = strlen(str);
    if (len < targetLen) {
        memmove(str + (targetLen - len), str, len + 1);
        memset(str, '0', targetLen - len);
    }
}

// Helper function to add two positive numbers (strings)
bigint addPositive(bigint a, bigint b) {
    bigint ans;
    memset(ans.s, '0', SIZE);
    ans.s[SIZE - 1] = '\0';
    ans.sign = 1;

    int carry = 0, i = strlen(a.s) - 1, j = strlen(b.s) - 1, k = SIZE - 2;

    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a.s[i--] - '0';
        if (j >= 0) sum += b.s[j--] - '0';
        ans.s[k--] = '0' + (sum % 10);
        carry = sum / 10;
    }
    if (k < 0) {
        printf("Error\n");
        ans.s[0] = '\0';
        return ans;
    }
    memmove(ans.s, ans.s + k + 1, SIZE - k - 1);
    return ans;
}

// Helper function to subtract two positive numbers (assumes a >= b)
bigint subtractPositive(bigint a, bigint b) {
    bigint ans;
    memset(ans.s, '0', SIZE);
    ans.s[SIZE - 1] = '\0';
    ans.sign = 1;

    int borrow = 0, i = strlen(a.s) - 1, j = strlen(b.s) - 1, k = SIZE - 2;

    while (i >= 0) {
        int diff = (a.s[i--] - '0') - (j >= 0 ? b.s[j--] - '0' : 0) - borrow;
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        ans.s[k--] = '0' + diff;
    }
    memmove(ans.s, ans.s + k + 1, SIZE - k - 1);
    return ans;
}

// Helper function to compare absolute values of two bigints
int compareAbs(bigint a, bigint b) {
    int lenA = strlen(a.s), lenB = strlen(b.s);
    if (lenA != lenB) return lenA - lenB;
    return strcmp(a.s, b.s);
}

int checkOverflow(const char *s) {
    return strlen(s) >= SIZE;
}

void removeLeadingZeros(bigint *num) {
    int i = 0;
    while (num->s[i] == '0' && num->s[i + 1] != '\0') {
        i++;
    }
    if (i > 0) {
        memmove(num->s, num->s + i, strlen(num->s) - i + 1);
    }
    // Handle case where result is "0"
    if (strlen(num->s) == 0) {
        strcpy(num->s, "0");
        num->sign = 1;
    }
}

bigint addbigint(bigint a, bigint b) {
    bigint ans;
    memset(ans.s, '0', SIZE);
    ans.s[SIZE - 1] = '\0';

    if (a.sign == b.sign) {
        int carry = 0, i = strlen(a.s) - 1, j = strlen(b.s) - 1, k = SIZE - 2;

        while (i >= 0 || j >= 0 || carry) {
            int sum = carry;
            if (i >= 0) sum += a.s[i--] - '0';
            if (j >= 0) sum += b.s[j--] - '0';
            ans.s[k--] = '0' + (sum % 10);
            carry = sum / 10;
        }
        if (k < 0) {
            printf("Error\n");
            ans.s[0] = '\0';
            return ans;
        }
        memmove(ans.s, ans.s + k + 1, SIZE - k - 1);
        ans.sign = a.sign;
    } else {
        b.sign *= -1;
        return subtractbigint(a, b);
    }
    removeLeadingZeros(&ans);
    return ans;
}

bigint subtractbigint(bigint a, bigint b) {
    bigint ans;
    memset(ans.s, '0', SIZE);
    ans.s[SIZE - 1] = '\0';

    if (a.sign != b.sign) {
        b.sign *= -1;
        return addbigint(a, b);
    }

    int cmp = compareAbs(a, b);
    if (cmp == 0) {
        strcpy(ans.s, "0");
        ans.sign = 1;
        return ans;
    }

    bigint larger = cmp > 0 ? a : b;
    bigint smaller = cmp < 0 ? a : b;

    int borrow = 0, i = strlen(larger.s) - 1, j = strlen(smaller.s) - 1, k = SIZE - 2;

    while (i >= 0) {
        int diff = (larger.s[i--] - '0') - (j >= 0 ? smaller.s[j--] - '0' : 0) - borrow;
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        ans.s[k--] = '0' + diff;
    }
    if (k < 0) {
        printf("Error\n");
        ans.s[0] = '\0';
        return ans;
    }
    memmove(ans.s, ans.s + k + 1, SIZE - k - 1);
    ans.sign = cmp > 0 ? a.sign : -a.sign;
    removeLeadingZeros(&ans);
    return ans;
}

// Traditional O(n²) multiplication for small numbers
bigint multiplyTraditional(bigint a, bigint b) {
    bigint ans;
    memset(ans.s, '0', SIZE - 1);
    ans.s[SIZE - 1] = '\0';
    ans.sign = a.sign * b.sign;

    int l1 = strlen(a.s), l2 = strlen(b.s);
    if (l1 + l2 >= SIZE) {
        printf("Error\n");
        ans.s[0] = '\0';
        return ans;
    }

    int *result = (int*)calloc(l1 + l2, sizeof(int));
    
    for (int i = l1 - 1; i >= 0; i--) {
        for (int j = l2 - 1; j >= 0; j--) {
            int prod = (a.s[i] - '0') * (b.s[j] - '0');
            int pos1 = i + j, pos2 = i + j + 1;
            int sum = prod + result[pos2];
            
            result[pos2] = sum % 10;
            result[pos1] += sum / 10;
        }
    }

    int i = 0;
    while (i < l1 + l2 && result[i] == 0) i++;
    
    if (i == l1 + l2) {
        strcpy(ans.s, "0");
    } else {
        int k = 0;
        while (i < l1 + l2) {
            ans.s[k++] = '0' + result[i++];
        }
        ans.s[k] = '\0';
    }

    free(result);
    removeLeadingZeros(&ans);
    return ans;
}

// Karatsuba multiplication algorithm
bigint karatsubaMultiply(bigint a, bigint b) {
    int lenA = strlen(a.s);
    int lenB = strlen(b.s);
    
    // Base case: use traditional multiplication for small numbers
    if (lenA <= KARATSUBA_THRESHOLD || lenB <= KARATSUBA_THRESHOLD) {
        return multiplyTraditional(a, b);
    }
    
    // Make both numbers same length by padding with zeros
    int maxLen = lenA > lenB ? lenA : lenB;
    if (maxLen % 2 == 1) maxLen++; // Make it even
    
    char tempA[SIZE] = {0};
    char tempB[SIZE] = {0};
    strcpy(tempA, a.s);
    strcpy(tempB, b.s);
    padWithZeros(tempA, maxLen);
    padWithZeros(tempB, maxLen);
    
    int mid = maxLen / 2;
    
    // Split the numbers
    bigint high1 = createBigint("");
    bigint low1 = createBigint("");
    bigint high2 = createBigint("");
    bigint low2 = createBigint("");
    
    strncpy(high1.s, tempA, mid);
    high1.s[mid] = '\0';
    strcpy(low1.s, tempA + mid);
    
    strncpy(high2.s, tempB, mid);
    high2.s[mid] = '\0';
    strcpy(low2.s, tempB + mid);
    
    high1.sign = low1.sign = a.sign;
    high2.sign = low2.sign = b.sign;
    
    removeLeadingZeros(&high1);
    removeLeadingZeros(&low1);
    removeLeadingZeros(&high2);
    removeLeadingZeros(&low2);
    
    // Three recursive calls
    bigint z0 = karatsubaMultiply(low1, low2);     // low1 * low2
    bigint z2 = karatsubaMultiply(high1, high2);   // high1 * high2
    
    // Calculate (low1 + high1) and (low2 + high2)
    bigint sum1 = addPositive(low1, high1);
    bigint sum2 = addPositive(low2, high2);
    bigint z1_temp = karatsubaMultiply(sum1, sum2);
    
    // z1 = z1_temp - z2 - z0
    bigint z1 = subtractPositive(z1_temp, z2);
    z1 = subtractPositive(z1, z0);
    
    // Create powers of 10 for shifting
    bigint shift2 = createBigint("1");
    bigint shift1 = createBigint("1");
    
    // Add 2*mid zeros to z2 (multiply by 10^(2*mid))
    for (int i = 0; i < 2 * mid; i++) {
        strcat(shift2.s, "0");
    }
    z2 = multiplyTraditional(z2, shift2);
    
    // Add mid zeros to z1 (multiply by 10^mid)
    for (int i = 0; i < mid; i++) {
        strcat(shift1.s, "0");
    }
    z1 = multiplyTraditional(z1, shift1);
    
    // Result = z2 + z1 + z0
    bigint result = addPositive(z2, z1);
    result = addPositive(result, z0);
    
    result.sign = a.sign * b.sign;
    removeLeadingZeros(&result);
    return result;
}

bigint multiplybigint(bigint a, bigint b) {
    // Handle special cases
    if (strcmp(a.s, "0") == 0 || strcmp(b.s, "0") == 0) {
        bigint zero = createBigint("0");
        return zero;
    }
    
    if (strcmp(a.s, "1") == 0) {
        b.sign = a.sign * b.sign;
        return b;
    }
    
    if (strcmp(b.s, "1") == 0) {
        a.sign = a.sign * b.sign;
        return a;
    }
    
    // Check for potential overflow
    int l1 = strlen(a.s), l2 = strlen(b.s);
    if (l1 + l2 >= SIZE) {
        bigint error;
        printf("Error\n");
        error.s[0] = '\0';
        return error;
    }
    
    // Use Karatsuba multiplication
    return karatsubaMultiply(a, b);
}

int main() {
    bigint a, b, result;
    int choice;

    printf("Enter first number: ");
    scanf("%s", a.s);
    if (a.s[0] == '-') {
        a.sign = -1;
        memmove(a.s, a.s + 1, strlen(a.s));
    } else {
        a.sign = 1;
    }

    printf("Enter second number: ");
    scanf("%s", b.s);
    if (b.s[0] == '-') {
        b.sign = -1;
        memmove(b.s, b.s + 1, strlen(b.s));
    } else {
        b.sign = 1;
    }

    printf("Choose operation: 1 for Addition, 2 for Subtraction, 3 for Multiplication: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            result = addbigint(a, b);
            if (result.s[0] == '\0') break;
            if (result.sign == -1 && strcmp(result.s, "0") != 0) printf("-");
            printf("%s\n", result.s);
            break;
        case 2:
            result = subtractbigint(a, b);
            if (result.s[0] == '\0') break;
            if (result.sign == -1 && strcmp(result.s, "0") != 0) printf("-");
            printf("%s\n", result.s);
            break;
        case 3:
            result = multiplybigint(a, b);
            if (result.s[0] == '\0') break;
            if (result.sign == -1 && strcmp(result.s, "0") != 0) printf("-");
            printf("%s\n", result.s);
            break;
        default:
            printf("Invalid choice\n");
    }

    return 0;
}
