#include<stdio.h>
#include<math.h>

int getRepresent(int x,int n)
{
	int y=0;
	int i;
	for(i=0;i<n;i+=4)
	{
		if(((x >> i) & 1)==1||((x >> (i+1)) & 1)==1||((x >> (i+2)) & 1)==1||((x >> (i+3)) & 1)==1)
		y+=(1 << (i/4));
	}
	
	return y;
}

int mixcolumn(int x)
{
	int i;
	int y=0;
	int Y[4],X[4];
	for(i=0;i<4;i++)
	X[i]=((x >> (4*i)) & 1)*1+((x >> (4*i+1)) & 1)*2+((x >> (4*i+2)) & 1)*4+((x >> (4*i+3)) & 1)*8;
	
//	Y[0]=X[1]^X[2]^X[3];
//	Y[1]=X[0]^X[2]^X[3];
//	Y[2]=X[1]^X[0]^X[3];
//	Y[3]=X[1]^X[2]^X[0];

	Y[3]=X[0]^X[1]^X[3];
	Y[2]=X[3];
	Y[1]=X[1]^X[2];
	Y[0]=X[1]^X[3];

//	Y[3]=X[0]^X[1]^X[3];
//	Y[2]=X[0]^X[2];
//	Y[1]=X[1];
//	Y[0]=X[0];
	
	for(i=0;i<4;i++)
	y=y+Y[i]*(1 << (4*i));
	
	return y;
}

int weight(int x)
{
	int i;
	int y=0;
	
	for(i=0;i<4;i++)
	y+=((x >> i) & 1);
	
	return y;
}

int main()
{
	int dim=2;
	int numBPT[16][16]={0};
	double BPT[16][16];
	int i,j,x,y;
	int X[4];
	for(X[0]=0;X[0]<(1 << dim);X[0]++)
	{
		for(X[1]=0;X[1]<(1 << dim);X[1]++)
		{
			for(X[2]=0;X[2]<(1 << dim);X[2]++)
			{
				for(X[3]=0;X[3]<(1 << dim);X[3]++)
				{
					x=X[0]*1+X[1]*16+X[2]*256+X[3]*4096;
					y=mixcolumn(x);
					i=getRepresent(x,16);
					j=getRepresent(y,16);
					numBPT[i][j]++;
				}
			}
		}
	}
	
	for(i=0;i<16;i++)
	{
		for(j=0;j<16;j++)
		BPT[i][j]=numBPT[i][j]/pow(((1 << dim)-1),weight(i));

	}
	
	for(i=0;i<16;i++)
	{
		for(j=0;j<16;j++)
		{
			printf("%lf,",BPT[i][j]);
			
		}
		printf("\n");
	}

	return 0;
}
