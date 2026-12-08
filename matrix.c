#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define N 100
#define BLOCK 25

int main(int argc, char *argv[])
{
    int rank, size;
    int A[N][N], B[N][N], C[N][N];

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0)
    {
        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++)
            {
                A[i][j] = (i + j) % 10;
                B[i][j] = (i * 2 + j) % 10;
                C[i][j] = 0;
            }
        }
    }

    MPI_Bcast(A, N*N, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(B, N*N, MPI_INT, 0, MPI_COMM_WORLD);

    int localC[N][N] = {0};

    int blocksPerRow = N / BLOCK;
    int totalBlocks = blocksPerRow * blocksPerRow;

    for (int block = rank; block < totalBlocks; block += size)
    {
        int blockRow = block / blocksPerRow;
        int blockCol = block % blocksPerRow;

        int startRow = blockRow * BLOCK;
        int startCol = blockCol * BLOCK;

        for (int i = startRow; i < startRow + BLOCK; i++)
        {
            for (int j = startCol; j < startCol + BLOCK; j++)
            {
                for (int k = 0; k < N; k++)
                {
                    localC[i][j] += A[i][k] * B[k][j];
                }
            }
        }
    }

    MPI_Reduce(localC, C, N*N, MPI_INT,
               MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0)
    {
        printf("\nDistributed Matrix Multiplication Completed!\n");
        printf("Matrix Size: %d x %d\n", N, N);
        printf("Block Size: %d x %d\n", BLOCK, BLOCK);
        printf("Total Blocks: %d\n", totalBlocks);
        printf("Number of Processes: %d\n", size);

        printf("\nFirst 10 x 10 elements of Result Matrix:\n");

        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 10; j++)
            {
                printf("%6d", C[i][j]);
            }
            printf("\n");
        }
    }

    MPI_Finalize();

    return 0;
}