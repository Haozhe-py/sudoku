#include<iostream>

using namespace std;

// Block size
#define _BLK ((int)3)
// Number of blocks per row/col
#define _N_BLK_PER_R_C ((int)3)
// Number of blocks in total
#define _N_BLK (_N_BLK_PER_R_C*_N_BLK_PER_R_C)
// Sudoku size
#define _RCSIZE (_BLK*_N_BLK_PER_R_C)
#define _SIZE (_RCSIZE*_RCSIZE)

int b1[_RCSIZE+3][_RCSIZE+3], // Row
    b2[_RCSIZE+3][_RCSIZE+3], // Col
    b3[_N_BLK +3][_RCSIZE+3]; // Block

int sudoku[_RCSIZE+3][_RCSIZE+3];
int ans=0, max_ans=5;
bool highlight[_RCSIZE+3][_RCSIZE+3];

int compute_row(int x){
	return (x-1)/_RCSIZE + 1;
}

int compute_col(int x){
	return (x-1)%_RCSIZE + 1;
}

int compute_blk(int row, int col){
	int a = (col-1)/_BLK + 1;
        int b = (row-1)/_BLK * _N_BLK_PER_R_C;
        return a+b;
}

int compute_blk(int x){
	int row = compute_row(x),
	    col = compute_col(x);
	return compute_blk(row, col);
}

void dfs(int x){
	if (x>_SIZE){
		++ans;
		// Show the result
		cout<<'\n';
		for (int i=1; i<=_RCSIZE; ++i) {
			for (int j=1; j<=_RCSIZE; ++j) {
				if (highlight[i][j])
					cout<<"\033[32m";
				else
					cout<<"\033[90m";
				cout<<sudoku[i][j];
				cout<<"\033[0m";
				if (j<_RCSIZE) cout<<' ';
			}
			cout<<'\n';
		}
		cout<<"\033[31m------------\033[0m\n";
		return;
	}
	if (ans>=max_ans) return;
	int row=compute_row(x),
	    col=compute_col(x);
	int blk=compute_blk(row, col);

	if (sudoku[row][col]!=0){
		dfs(x+1);
		return;
	}

	// cout<<x<<": ("<<row<<','<<col<<")  Block "<<blk<<'\n';

	for (int i=1; i<=_RCSIZE; ++i) {
		if (b1[row][i]==0 && b2[col][i]==0 && b3[blk][i]==0) {
			b1[row][i] = b2[col][i] = b3[blk][i] = 1;
			sudoku[row][col] = i;
			dfs(x+1);
			b1[row][i] = b2[col][i] = b3[blk][i] = 0;
			sudoku[row][col] = 0;
		}
	}
	return;
}

int main() {
	int cur;
	cout<<"\033[?1049h\033[HPlease enter a 9x9 Sudoku puzzle. Use 0 as a placeholder for empty cells.\n";
	for (int i=1; i<=_RCSIZE; ++i)
		for (int j=1; j<=_RCSIZE; ++j) {
			cin>>cur;
			if (cur<0 || cur>_RCSIZE){
				cout<<"\033[?1049l";
				cerr<<"Error: Invalid input "<<cur<<'\n';
				return 0;
			}
			sudoku[i][j]=cur;
			if(cur!=0){
				highlight[i][j]=false;
				b1[i][cur]=1;
				b2[j][cur]=1;
				b3[compute_blk(i,j)][cur]=1;
			}
			else
				highlight[i][j]=true;
		}
	cout<<"\033[?1049l";
	dfs(1);
	cout<<"\n\033[37mGot \033[32m"<<ans;
	if (ans>1)
		cout<<"\033[37m different answers. \033[0m\n";
	else
		cout<<"\033[37m answer. \033[0m\n";
	return 0;
}

