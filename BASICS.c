#include <stdio.h>

// Input
void input(int a[10][10], int r, int c){
    for(int i=0;i<r;i++){
        for(int j=0;j<c;j++){
            scanf("%d",&a[i][j]);
        }
    }
}

// Display
void display(int a[10][10], int r, int c){
    for(int i=0;i<r;i++){
        for(int j=0;j<c;j++){
            printf("%d ",a[i][j]);
        }
        printf("\n");
    }
}

// Addition
void add(int a[10][10], int b[10][10], int r, int c){
    int res[10][10];
    for(int i=0;i<r;i++){
        for(int j=0;j<c;j++){
            res[i][j] = a[i][j] + b[i][j];
        }
    }
    printf("Sum:\n");
    display(res,r,c);
}

// Subtraction
void sub(int a[10][10], int b[10][10], int r, int c){
    int res[10][10];
    for(int i=0;i<r;i++){
        for(int j=0;j<c;j++){
            res[i][j] = a[i][j] - b[i][j];
        }
    }
    printf("Subtraction:\n");
    display(res,r,c);
}

// REAL Multiplication
void multiply(int a[10][10], int b[10][10], int r, int c){
    int res[10][10];

    for(int i=0;i<r;i++){
        for(int j=0;j<c;j++){
            res[i][j] = 0;
            for(int k=0;k<c;k++){
                res[i][j] += a[i][k] * b[k][j];
            }
        }
    }

    printf("Multiplication:\n");
    display(res,r,c);
}

// Transpose
void transpose(int a[10][10], int r, int c){
    int t[10][10];

    for(int i=0;i<c;i++){
        for(int j=0;j<r;j++){
            t[i][j] = a[j][i];
        }
    }

    printf("Transpose:\n");
    display(t,c,r);
}

// Determinant (2x2)
void determinant(int a[10][10], int r, int c){
    if(r==2 && c==2){
        int det = a[0][0]*a[1][1] - a[0][1]*a[1][0];
        printf("Determinant = %d\n",det);
    } else {
        printf("Only for 2x2 matrix\n");
    }
}

// Trace
void trace(int a[10][10], int r, int c){
    if(r == c){
        int t = 0;
        for(int i=0;i<r;i++){
            t += a[i][i];
        }

        printf("Trace = %d\n", t);

        if(t == 0)
            printf("Balanced diagonal values\n");
        else if(t > 0)
            printf("Positive diagonal sum\n");
        else
            printf("Negative diagonal sum\n");

    } else {
        printf("Not a square matrix\n");
    }
}

// Determinant for 3x3
int det3(int a[10][10]){
    int det;

    det = a[0][0]*(a[1][1]*a[2][2] - a[1][2]*a[2][1])
        - a[0][1]*(a[1][0]*a[2][2] - a[1][2]*a[2][0])
        + a[0][2]*(a[1][0]*a[2][1] - a[1][1]*a[2][0]);

    return det;
}

// Inverse for 3x3
void inverse3(int a[10][10]){
    int det = det3(a);

    if(det == 0){
        printf("Inverse not possible\n");
        return;
    }

    float adj[3][3];

    adj[0][0] =  (a[1][1]*a[2][2] - a[1][2]*a[2][1]);
    adj[0][1] = -(a[1][0]*a[2][2] - a[1][2]*a[2][0]);
    adj[0][2] =  (a[1][0]*a[2][1] - a[1][1]*a[2][0]);

    adj[1][0] = -(a[0][1]*a[2][2] - a[0][2]*a[2][1]);
    adj[1][1] =  (a[0][0]*a[2][2] - a[0][2]*a[2][0]);
    adj[1][2] = -(a[0][0]*a[2][1] - a[0][1]*a[2][0]);

    adj[2][0] =  (a[0][1]*a[1][2] - a[0][2]*a[1][1]);
    adj[2][1] = -(a[0][0]*a[1][2] - a[0][2]*a[1][0]);
    adj[2][2] =  (a[0][0]*a[1][1] - a[0][1]*a[1][0]);

    float inv[3][3];
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            inv[i][j] = adj[j][i] / det;
        }
    }

    printf("Inverse Matrix:\n");
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            printf("%.2f ", inv[i][j]);
        }
        printf("\n");
    }
}

int main(){
    int a[10][10], b[10][10];
    int r, c, choice;

    printf("Enter rows and columns: ");
    scanf("%d %d",&r,&c);

    printf("Enter Matrix A:\n");
    input(a,r,c);

    printf("Matrix A:\n");
    display(a,r,c);

    printf("Enter Matrix B:\n");
    input(b,r,c);

    printf("Matrix B:\n");
    display(b,r,c);

    do {
        printf("\n--- Menu ---\n");
        printf(" 1. Addition\n");
        printf(" 2. Subtraction\n");
        printf(" 3. Multiplication\n");
        printf(" 4. Transpose\n");
        printf(" 5. Determinant (2x2 / 3x3)\n");
        printf(" 6. Trace\n");
        printf(" 7. Inverse (3x3 only)\n");
        printf("11. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:  add(a, b, r, c);           break;
            case 2:  sub(a, b, r, c);           break;
            case 3:  multiply(a, b, r, c);      break;
            case 4:  transposeMatrix(a, r, c);  break;
            case 5:  determinant(a, r, c);      break;
            case 6:  trace(a, r, c);            break;
            case 7:
                if (r == 3 && c == 3)
                    inverse3(a);
                else
                    printf("Inverse only supported for 3x3 matrix.\n");
                break;
            case 11:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 11);

    return 0;
}
