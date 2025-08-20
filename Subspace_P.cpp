

#define NNN 8 
#include "AllSubspace.h" 
#include "famous_Sbox.txt" 
#define SIZE (1 << NNN) 


int SubspaceP(UINT_N V[], int size, int Table[][SIZE])
{
	int i,j;
	int P = 0; 

	for(i = 0; i < size; i++) 
	{
		for(j = 0; j < size; j++) 
		{
			P += Table[V[i]][V[j]];
		}
	}

	return P;
}

void PrintResult(int k, int Dmax, int Lmax, int inxV[2], bool VIEW)
{
	UINT_N Vtmp[1 << NNN];
	FILE *fpr; char FILENAME[16] = "Subspace_ 2.dat";  
	double p; int i;
	
	int Dbound = 1 <<  (k + NNN);	int Lbound = 1 << (2 * NNN + k);
	
	if(VIEW)
	{
		FILENAME[9]=k / 10 + '0'; FILENAME[10] = k % 10 + '0';
		fpr = fopen(FILENAME,"rb+");
		fseek(fpr,sizeof(*Vtmp) * (1 << k) * inxV[0],0);	fread(Vtmp,sizeof(*Vtmp) * (1 << k),1,fpr);  
	}
	
	p = (double) Dmax / Dbound;
	printf("the differential and linear probability of %dw space£º 	\n",k);	
	printf("	differential£º%8d / %8d	= %5f,	V_%-8d =  { ",Dmax,Dbound,p,inxV[0]);	
	if(VIEW)	{ for(i = 0; i < (1 << k); i++) printf("%x,",Vtmp[i]); fclose(fpr);}	else printf("~");
	printf(" }\n");
	
	p = (double) Lmax / Lbound; printf("	linear£º%8d / %8d	= %5f,	V_%-8d =  { ",Lmax,Lbound,p,inxV[1]);
	if(VIEW)	
	{ 
		fpr = fopen(FILENAME,"rb+");
		fseek(fpr,sizeof(*Vtmp) * (1 << k) * inxV[1],0);	fread(Vtmp,sizeof(*Vtmp) * (1 << k),1,fpr); 
		for(i = 0; i < (1 << k); i++) printf("%x,",Vtmp[i]);	
		fclose(fpr);
	}	else printf("~");
	printf(" }\n");	
	printf("\n");
}


void List_SubspaceP(int S[], unsigned int SubspaceNum[NNN], bool VIEW) 
{
	int DDT[SIZE][SIZE] = {0};
	int LAT[SIZE][SIZE] = {0};
	int sqrL[SIZE][SIZE] = {0};
	int i,j,k; 
	

	for(i = 0; i < SIZE; i++)
	{
		for(j = 0; j < SIZE; j++)
		{
			int out = S[i ^ j] ^ S[j];
			DDT[i][out]++;
		}
	}

	for(i = 0; i < SIZE; i++)
	{
		for(j = 0; j < SIZE; j++)
		{
			for(k = 0; k < SIZE; k++)
			{
				int temp = i & k ^ j & Midori_4[k];
				int t = 0;
				for(int l = 0; l < NNN; l++) t ^= (temp >> l); 
				t = t & 1;
				if(t == 0) LAT[i][j]++;
				else  LAT[i][j]--;
			}
		}
	}
 
	for(i = 0; i < SIZE; i++) for(j = 0; j < SIZE; j++) sqrL[i][j] = LAT[i][j] * LAT[i][j];
	

	int Dmax[NNN] = {0}, Lmax[NNN] = {0}, inxV[NNN][2]; 
	int Ptmp; UINT_N Vtmp[1 << NNN]; 
	FILE *fpr;	double p; 	
	for(k = 2; k < NNN; k++) 
	{
		char FILENAME[16] = "Subspace_ 2.dat";  FILENAME[9]=k / 10 + '0'; FILENAME[10] = k % 10 + '0'; fpr = fopen(FILENAME,"rb+");
		for(i = 0; i < SubspaceNum[k]; i++)  
		{

			fread(Vtmp,sizeof(*Vtmp) * (1 << k),1,fpr); 

			Ptmp = SubspaceP(Vtmp,(1 << k),DDT);	
			if(Dmax[k] < Ptmp) {	Dmax[k] = Ptmp; inxV[k][0] = i;	} 

			Ptmp = SubspaceP(Vtmp,(1 << k),sqrL);	
			if(Lmax[k] < Ptmp) {	Lmax[k] = Ptmp; inxV[k][1] = i;	}  	

		}
		fclose(fpr);

		PrintResult(k,Dmax[k],Lmax[k],inxV[k],VIEW);			
	}
	{	 
		for(i = 0; i < (1 << NNN); i++)	Vtmp[i] = i; k = NNN-1;
 
		Ptmp = SubspaceP(Vtmp,(1 << NNN),DDT);	
		if(Dmax[k] < Ptmp) {	Dmax[k] = Ptmp; inxV[k][0] = i;	} 

		Ptmp = SubspaceP(Vtmp,(1 << NNN),sqrL);	
		if(Lmax[k] < Ptmp) {	Lmax[k] = Ptmp; inxV[k][1] = i;	} 	
		PrintResult(NNN,Dmax[k],Lmax[k],inxV[k],0);
	}
}

int main()
{	
	unsigned int SubspaceNum[NNN]; Subspace_Num(SubspaceNum);

	
	List_SubspaceP(Midori_8[0],SubspaceNum,0);

	
}
