
#ifndef NNN
	#define NNN 4
#endif
#define TOLERANCE 1 
#include <stdio.h> 
#include <stdlib.h> 
#include <string.h> 
#include <math.h> 
#include <malloc.h> 

#if NNN <= 8
typedef unsigned char UINT_N; 
#elif NNN <= 16  
typedef unsigned short UINT_N; 
#endif


void  QuickSort(UINT_N arr[],int low, int high)
{
	if(low >= high) return; 
	
	int key = arr[low]; 
	int i = low; 
	int j = high; 
	
	while(i < j)  
	{
		while(arr[j] >= key && i < j)	j--; 
		arr[i] = arr[j]; 
		while(arr[i] <= key && i < j) i++;
		arr[j] = arr[i]; 
	}	
	arr[i] = key; 
	QuickSort(arr,low,i-1); 
	QuickSort(arr,i+1,high); 
} 


int SubspaceOrder(UINT_N V1[], UINT_N V2[], int dim)
{
	int flag = 0;
	for(int i = 0; i < dim; i++)
	{
		if( V1[i] > V2[i] ) return 0;
		else if( V1[i] < V2[i] ) return 1;
		else flag++; 
	}
	return flag;
} 


int Subspace_2(bool VIEW)
{
	FILE *fp1; FILE *fp; 
	fp1 = fopen("Subspace_02.dat","wb+");
	if(VIEW)  fp = fopen("Subspace_02.txt","w+");
	int i,j;
	int num = 0;
	UINT_N V[4] = {0};  
	for(i = 1; i < (1 << NNN) - 2; i++)
	{
		for(j = i+1; j < (1 << NNN) - 1; j++)
		{
			int temp;
			temp = i ^ j;
			if(temp > j) 
			{
				if(VIEW)	fprintf(fp,"V_%d={0, %.2x, %.2x, %.2x,}\n",num,i,j,i^j);
				V[0] = 0;	V[1] = i;	V[2] = j;	V[3] = i^j; 
				fwrite(V,sizeof(V),1,fp1);
				num++;
			}
		}
	}
	if(VIEW)	fclose(fp);	
	fclose(fp1);
	return num;
}


int Subspace_3(unsigned int size[], bool VIEW)
{
	int i,j,k;

	UINT_N **V = (UINT_N **) malloc(sizeof(UINT_N *) * (size[3]+TOLERANCE)); for(i = 0; i < (size[3]+TOLERANCE); i++)	V[i] = (UINT_N *) malloc(sizeof(UINT_N) * 8);
	unsigned int *inx = (unsigned int *) malloc(sizeof(unsigned int) * (size[3]+TOLERANCE));
	if( V == NULL || inx == NULL )	{printf("malloc failed\n");	getchar(); exit(0); }

	int num = 0;

	FILE *fpr; 	fpr = fopen("Subspace_02.dat","rb+");
	UINT_N V_temp[8] = {0}; 
	UINT_N TMP[4] = {0};	

	for(i = 0; i < size[2]; i++)
	{		
		fread(TMP,sizeof(*TMP) * 4,1,fpr);  

		int record[1<<NNN]={0}; 
		for(j = 0; j < 4; j++ )	record[TMP[j]] = 1;  


		for(j = 1; j < (1 << NNN); j++)
		{	

			if( record[j] == 1 )  continue;
			for(k = 0; k < 4; k++)	V_temp[k] = TMP[k];
			for(k = 4; k < 8; k++)	V_temp[k] = (UINT_N) (V_temp[k-4] ^ j); 

			if( num == 0 )
			{	
				for(k = 0; k < 8; k++) {	V[num][k] = V_temp[k]; record[V_temp[k]] = 1;	} 	

				num++; 
				inx[0] = 0;	
				continue;
			}
 
			QuickSort(V_temp,0,7);
			int low = 0;	int high = num - 1;
			while( low <= high )
			{
				int mid = low + (high - low) / 2;
				int temp = SubspaceOrder(V[inx[mid]],V_temp,8); 
				if( temp == 0 ) high = mid - 1; 
				else if( temp == 1 ) low = mid + 1; 
				else if( temp == 8 ) break; 
			}
			if(low > high)
			{

				for(k = num - 1; k >= low; k--)	inx[k+1] = inx[k]; inx[low] = num; 
				for(k = 0; k < 8; k++) {	V[num][k] = V_temp[k]; record[V_temp[k]] = 1; } num++; 
			}

		}
		
	}

 
	FILE *fp; FILE *fpw;
	fpw = fopen("Subspace_03.dat","wb+");
	for(i = 0; i < num; i++)	for(k = 0; k < 8; k++)	fwrite(&V[i][k],sizeof(**V),1,fpw);
	if(VIEW) 
	{
		fp = fopen("Subspace_03.txt","w+");	
		for(i = 0; i < num; i++)
		{	
			fprintf(fp,"V_%d={ ",i); 
			for(j = 0; j < 8; j++) fprintf(fp,"%.2x, ",V[inx[i]][j]);	 
			fprintf(fp,"}\n");	
		}	
	} 
	
 
	free(inx); for(i = 0; i <  (size[3]+TOLERANCE); i++)	free(V[i]);	free(V); 
	if(VIEW)	fclose(fp);
	fclose(fpw);	fclose(fpr);
	return num;
} 


int Subspace_D(int D, unsigned int size[], bool VIEW)
{
	int i,j,k;

	UINT_N **V = (UINT_N **) malloc(sizeof(UINT_N *) * (size[D] + TOLERANCE)); for(i = 0; i < (size[D] + TOLERANCE); i++)	V[i] = (UINT_N *) malloc(sizeof(UINT_N) * (1 << D));
	unsigned int *inx = (unsigned int *) malloc(sizeof(unsigned int) * (size[D] + TOLERANCE));
	if( V == NULL || inx == NULL )	{printf("malloc failed\n");	getchar(); exit(0); }


	int num = 0;
	FILE *fpr; 	char FILENAME[16] = "Subspace_ 2.dat";  FILENAME[9] = (D - 1) / 10 + '0'; FILENAME[10] = (D - 1) % 10 + '0'; fpr = fopen(FILENAME,"rb+");
	UINT_N V_temp[1 << D] = {0}; 
	UINT_N TMP[1 << (D - 1)] = {0};	
	for(i = 0; i < size[D - 1]; i++)
	{		
		fread(TMP,sizeof(*TMP) * (1 << (D - 1)),1,fpr); 
		int record[1 << NNN]={0};
		for(j = 0; j < (1 << (D - 1)); j++ )	record[TMP[j]] = 1; 

		for(j = 1; j < (1 << NNN); j++) 
		{	
			if( record[j] == 1 )  continue;
			for(k = 0; k < (1 << (D - 1)); k++)	V_temp[k] = TMP[k];
			for(k = (1 << (D - 1)); k < (1 << D); k++)	V_temp[k] = (UINT_N) (V_temp[k - (1 << (D - 1)) ] ^ j); 

			if( num == 0 )
			{	
				for(k = 0; k < (1 << D); k++) {	V[num][k] = V_temp[k]; record[V_temp[k]] = 1;	}	
				num++; 
				inx[0] = 0;	
				continue;
			}

			QuickSort(V_temp,0,(1 << D) - 1); 
			int low = 0;	int high = num - 1;
			while( low <= high )
			{
				int mid = low + (high - low) / 2;
				int temp = SubspaceOrder(V[inx[mid]],V_temp,1 << D);
				if( temp == 0 ) high = mid - 1; 
				else if( temp == 1 ) low = mid + 1; 
				else if( temp == (1 << D) ) break;  
			}
			if(low > high) 
			{
				for(k = num - 1; k >= low; k--)	inx[k+1] = inx[k]; inx[low] = num;
				for(k = 0; k < (1 << D); k++) {	V[num][k] = V_temp[k]; record[V_temp[k]] = 1; } num++;
			}
		}		
	}


	FILE *fp; FILE *fpw;
	FILENAME[9] = D / 10 + '0'; FILENAME[10] = D % 10 + '0'; fpw = fopen(FILENAME,"wb+");
	for(i = 0; i < num; i++)	for(k = 0; k < (1 << D); k++)	fwrite(&V[i][k],sizeof(**V),1,fpw);
	if(VIEW) 
	{
		FILENAME[12]='t'; FILENAME[13]='x'; FILENAME[14]='t'; fp = fopen(FILENAME,"w+");	
		for(i = 0; i < num; i++)
		{	
			fprintf(fp,"V_%d={ ",i); 
			for(j = 0; j < (1 << D); j++) fprintf(fp,"%.2x, ",V[inx[i]][j]);	 
			fprintf(fp,"}\n");	
		}	
	} 
	
 
	free(inx); for(i = 0; i <  (size[3]+TOLERANCE); i++)	free(V[i]);	free(V); 
	if(VIEW)	fclose(fp);
	fclose(fpw);	fclose(fpr);
	return num;
} 


void Subspace_Num(unsigned int SubspaceNum[NNN])
{
	
	unsigned long long num;
	for(int k = 2; k < NNN; k++)
	{
		num = 1;
		for(int i = 0; i < k; i++)
		{
			num *= ( pow(2,NNN) - pow(2,i) );
		}
		for(int i = 0; i < k; i++)
		{
			num /= ( pow(2,k) - pow(2,i) );
		}
		printf("%d-dim:  %d \n",k,num);
		SubspaceNum[k] = num;
	} 


}

void GeneralSubspace()
{
	unsigned int SubspaceNum[NNN]; Subspace_Num(SubspaceNum);
		

	unsigned int num;
	num = Subspace_2(1);  printf("the number of 2w subspaces %d \n",num);
	for(int i = 3; i < NNN; i++)
	{
		num = Subspace_D(i,SubspaceNum,1); printf("the number of %d w subspaces %d \n",i,num);	
	}	

	int D = NNN; int i,k;
	int V[1 << NNN];
	for(i = 0; i < (1 << NNN); i++)	V[i] = i;
 
	FILE *fpw; char FILENAME[16] = "Subspace_ 2.dat";
	FILENAME[9] = D / 10 + '0'; FILENAME[10] = D % 10 + '0'; fpw = fopen(FILENAME,"wb+");
	for(k = 0; k < (1 << D); k++)	fwrite(&V[k],sizeof(*V),1,fpw);
	fclose(fpw);
}

