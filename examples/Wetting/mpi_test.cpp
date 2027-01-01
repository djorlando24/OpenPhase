#include <iostream>
#include <mpi.h>

int main(int argc, char** argv) {
    // Initialize the MPI environment
    MPI_Init(&argc, &argv);

    // Get the total number of processes
    int world_size;
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);

    // Get the rank (ID) of the current process
    int world_rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);

    // Print a message from each process
    std::cout << "Hello from process " << world_rank 
              << " of " << world_size << std::endl;

    // Clean up the MPI environment
    MPI_Finalize();
    return 0;
}

