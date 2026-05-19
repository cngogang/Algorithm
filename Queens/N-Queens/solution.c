/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
void set_chessboard(int size, char map[size][size])
{
    for (int i = 0; i < size; ++i)
    {
        
        for(int j = 0; j < size; ++j)
        {
            map[i][j] = '.';
        }
    }
}

int is_no_queen_on_row(int size, char map[size][size], int col,  int row)
{
    for (int j = 0; j < size; j++)
    {
        if (map[row][j] == 'Q')
            return (0);
    }
    return (1); 
}

int is_no_queen_on_col(int size, char map[size][size], int col, int row )
{
    for (int i = 0; i < size; i++)
    {
        if (map[i][col] == 'Q')
            return (0);
    }
    return (1); 
}

int is_no_queen_on_diag(int size, char map[size][size], int col, int row)
{
    int i = row; 
    int j = col;
    for (; i >= 0 && j >= 0; --i, --j)
    {
        if (map[i][j] == 'Q')
            return (0);
    }
    i = row;
    j = col;
    for (; i >= 0 && j < size; --i, ++j)
    {
        if (map[i][j] == 'Q')
            return (0);
    }   
    return (1); 
}
int is_valid(int size, char map[size][size], int col, int row)
{
    if (is_no_queen_on_diag(size,map,col,row) && is_no_queen_on_row(size,map,col,row) && is_no_queen_on_col(size,map,col,row))
        {
            return (1);
        }
    return (0);
}
void print_array(int size, char map[size][size])
{
    printf("------------------\n");
    for (int i = 0; i < size; ++i)
    {
        for(int j = 0; j < size; ++j)
        {
            printf(" %c ", map[i][j]);
        }
        printf("\n");
    }
}

char *ft_strdup(int n, char map[n])
{
    char *ans = malloc(sizeof(char) * (n + 1));
    ans[n] = '\0';
    for (int i = 0; i < n; ++i)
    {
        ans[i] = map[i];
    }
    return (ans);
}

void add_solution(char ***ans, int *returnSize, int size, char map[size][size])
{
                ans[*returnSize] = (char **)malloc(sizeof(char *)  * (size)); 
                for (int j = 0; j < size; ++j)
                 { 
                    ans[*returnSize][j] = ft_strdup(size, map[j]);
                 }
                (*returnSize)++;
}



int Backtracking(int queens, int size, char map[size][size], int col, int row, int *returnSize, char ***ans)
{
    int old_pos = 0;
    if (!queens)
        return (1);
    if ( row < 0)
        return (0);
    if (col >= size)
        {
            if (row == 0)
                return (0);
            for (int j = 0; j < size; ++j)
            {
                if ((map)[row - 1][j] == 'Q')
                    old_pos = j;
                (map)[row - 1][j] = '.';
            }

            return (Backtracking(++queens, size, map, old_pos + 1, --row, returnSize, ans));
        }
 
    if (is_valid(size,map,col,row))
        {
            (map)[row][col] = 'Q';
            if (queens == 1)
            {
                add_solution(ans, returnSize, size, map);
                (map)[row][col] = '.';
                return (Backtracking(queens,size,map,++col, row, returnSize, ans));

            }

            return (Backtracking(--queens, size, map, 0, ++row, returnSize, ans));
        }
    else
        return (Backtracking(queens,size,map,++col, row, returnSize, ans));
}



char*** solveNQueens(int n, int* returnSize, int** returnColumnSizes) {
    
    char map[n][n];
    char ***ans_array = malloc(sizeof(char**) * (n * 40));
    *returnSize = 0;
        set_chessboard(n,map);
        Backtracking(n,n, map,0,0, returnSize, ans_array);
    *returnColumnSizes = malloc(sizeof(int) * (*returnSize));
    for (int i = 0; i < *returnSize; ++i)
    {
        (*returnColumnSizes)[i] = n;
    }
    return (ans_array);
}