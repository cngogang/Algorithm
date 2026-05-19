void set_board(int n, char map[n * n])
{
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n ; j++)
        {
            map[i * n + j] = '0';
        }
    }
}



int no_diag(int n, char map[n * n], int row, int col)
{
    int i = row;
    int j = col;
    for (; i >= 0 && j >= 0; --i, --j)
    {
        if (map[i * n + j] == '1')
            return (0);
    }
    i = row;
    j = col;
    for (; i >= 0 && j < n; --i, ++j)
    {
        
        if (map[i * n + j] == '1')
            return (0);
    }
    return (1);
}


int no_col(int n, char map[n * n], int row, int col)
{
    for (int i = 0; i < row; ++i)
    {
        if (map[i * n  + col] == '1')
            return (0);
    }
    return (1);
}

int no_row(int n, char map[n * n], int row, int col)
{
    for (int j = 0; j < col; ++j)
    {
        if (map[row * n + j] == '1')
            return (0);
    }
    return (1);
}


int is_valid(int n, char map[n * n], int row, int col)
{
    if (no_row(n, map, row, col) && no_col(n, map, row, col) && no_diag(n, map, row, col))
       {
        return (1);
       } 
    return (0);
}

void Backtracking(int n, int queens, char map[n * n], int row, int col, int *ans, int size)
{
    int last_pos = 0;
    if (row < 0)
        {
            return ;
        }
    if (col >= n)
    {
        if (!row)
            return ;

        for (int j = 0; j < n; ++j)
        {
            if (map[(row - 1) * size + j] == '1')
                last_pos = j;
            map[(row - 1) * size + j] = '0';
        }
        Backtracking(n, ++queens, map, row - 1, last_pos + 1, ans,  size);
    }  
    else if (is_valid(n, map, row, col))
    {
        if (queens == 1)
        {
            ++(*ans);
            Backtracking(n, queens, map, row, ++col, ans, size);
            
        }
        else
        {
        map[row * size + col] = '1';
        Backtracking(n, --queens, map, ++row, 0, ans, size);
        }

    }
    else
       {
         Backtracking(n, queens, map, row, ++col, ans, size);
       } 
}


int totalNQueens(int n) {

 char map[n * n];
 int ans = 0;
 set_board(n, map);
 Backtracking(n, n,map, 0,0, &ans, n);
 return (ans);
}