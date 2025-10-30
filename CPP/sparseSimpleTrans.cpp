#include <iostream>
using namespace std;

int main() {
    int r, c, nz = 0, r2, c2, nz2 = 0;
    cout << "Enter no. of rows and columns for both matrices: ";
    cin >> r >> c;
    r2 = r; c2 = c;

    int arr[r][c], a2[r2][c2];

    cout << "Enter elements of matrix 1:\n";
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++) {
            cin >> arr[i][j];
            if (arr[i][j] != 0) nz++;
        }

    cout << "Enter elements of matrix 2:\n";
    for (int i = 0; i < r2; i++)
        for (int j = 0; j < c2; j++) {
            cin >> a2[i][j];
            if (a2[i][j] != 0) nz2++;
        }

    // Sparse 1
    int sp[nz + 1][3];
    sp[0][0] = r; sp[0][1] = c; sp[0][2] = nz;
    int idx = 1;
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            if (arr[i][j] != 0)
                sp[idx][0] = i, sp[idx][1] = j, sp[idx++][2] = arr[i][j];

    // Sparse 2
    int sp2[nz2 + 1][3];
    sp2[0][0] = r2; sp2[0][1] = c2; sp2[0][2] = nz2;
    int idx2 = 1;
    for (int i = 0; i < r2; i++)
        for (int j = 0; j < c2; j++)
            if (a2[i][j] != 0)
                sp2[idx2][0] = i, sp2[idx2][1] = j, sp2[idx2++][2] = a2[i][j];

    // Add
    int res[nz + nz2 + 1][3];
    res[0][0] = r; res[0][1] = c;
    int i = 1, j = 1, k = 1;
    while (i <= nz && j <= nz2) {
        if (sp[i][0] == sp2[j][0] && sp[i][1] == sp2[j][1]) {
            res[k][0] = sp[i][0];
            res[k][1] = sp[i][1];
            res[k][2] = sp[i][2] + sp2[j][2];
            i++; j++; k++;
        } else if (sp[i][0] < sp2[j][0] ||
                  (sp[i][0] == sp2[j][0] && sp[i][1] < sp2[j][1])) {
            res[k][0] = sp[i][0];
            res[k][1] = sp[i][1];
            res[k][2] = sp[i][2];
            i++; k++;
        } else {
            res[k][0] = sp2[j][0];
            res[k][1] = sp2[j][1];
            res[k][2] = sp2[j][2];
            j++; k++;
        }
    }
    while (i <= nz) res[k][0] = sp[i][0], res[k][1] = sp[i][1], res[k++][2] = sp[i++][2];
    while (j <= nz2) res[k][0] = sp2[j][0], res[k][1] = sp2[j][1], res[k++][2] = sp2[j++][2];
    res[0][2] = k - 1;

    cout << "\nAdded Matrix (Sparse):\n";
    for (int x = 0; x <= res[0][2]; x++)
        cout << res[x][0] << " " << res[x][1] << " " << res[x][2] << endl;

    // ---------------- SIMPLE TRANSPOSE ----------------
    int tnz = res[0][2];
    int trows = res[0][1];
    int tcols = res[0][0];

    int simple[tnz + 1][3];
    simple[0][0] = trows; simple[0][1] = tcols; simple[0][2] = tnz;
    int k1 = 1;
    for (int col = 0; col < res[0][1]; col++)
        for (int i = 1; i <= tnz; i++)
            if (res[i][1] == col)
                simple[k1][0] = res[i][1],
                simple[k1][1] = res[i][0],
                simple[k1++][2] = res[i][2];

    cout << "\nSimple Transpose:\n";
    for (int x = 0; x <= tnz; x++)
        cout << simple[x][0] << " " << simple[x][1] << " " << simple[x][2] << endl;

    // ---------------- FAST TRANSPOSE ----------------
    int fast[tnz + 1][3];
    fast[0][0] = trows; fast[0][1] = tcols; fast[0][2] = tnz;
    int total[100] = {0}, index[100];
    for (int i = 1; i <= tnz; i++)
        total[res[i][1]]++;

    index[0] = 1;
    for (int i = 1; i < res[0][1]; i++)
        index[i] = index[i - 1] + total[i - 1];

    for (int i = 1; i <= tnz; i++) {
        int col = res[i][1];
        int pos = index[col]++;
        fast[pos][0] = res[i][1];
        fast[pos][1] = res[i][0];
        fast[pos][2] = res[i][2];
    }

    cout << "\nFast Transpose:\n";
    for (int x = 0; x <= tnz; x++)
        cout << fast[x][0] << " " << fast[x][1] << " " << fast[x][2] << endl;

    return 0;
}
