#include "PardisoSolver.h"

PardisoSolver::PardisoSolver()
{
}


PardisoSolver::~PardisoSolver()
{
	if (num == 0) return;
	phase = -1;                 /* Release internal memory. */
	pardiso(pt, &maxfct, &mnum, &mtype, &phase,
		&num, &ddum, ia.data(), ja.data(), &idum, &nrhs,
		iparm, &msglvl, &ddum, &ddum, &error);
}

void PardisoSolver::pardiso_init()
{
	mtype = -2; // Symmetric indefinite
	for (int i = 0; i < 64; i++) pt[i] = 0;
	for (int i = 0; i < 64; i++) iparm[i] = 0;

	result.clear();
	result.resize(num, 0);

	nrhs = 1;
	error = 0;
	msglvl = 0;
	maxfct = 1;
	mnum = 1;
	
	const char* var = getenv("OMP_NUM_THREADS");
	if(var != NULL)
		sscanf(var, "%d", &num_procs);
	else 
		num_procs = 1;

	// MKL Pardiso settings adapted from commercial PARDISO (commit 3edce12)
	// Original used libpardiso600-WIN-X86-64.dll on Windows, now using MKL PARDISO on Linux
	for (int i = 0; i < 64; i++) iparm[i] = 0;
	iparm[0] = 1;      /* No default values */
	iparm[1] = 2;      /* Fill-in reordering from METIS */
	// CHANGED: Added iparm[2] to match original behavior which set num_procs
	iparm[2] = num_procs; /* Number of processors (original set this explicitly) */
	iparm[3] = 0;      /* No iterative-direct algorithm */
	iparm[4] = 0;      /* No user-defined permutation */
	iparm[5] = 0;      /* Write solution on x */
	iparm[7] = 0;      /* Max numbers of iterative refinement steps (will be set to 1 in pardiso_solver) */
	// CHANGED: Reduced from 13 to 8 for more conservative pivot perturbation
	// Reason: 1E-13 is very aggressive; 1E-8 is closer to typical PARDISO defaults
	iparm[9] = 8;      /* Perturb the pivot elements with 1E-8 (more conservative than 1E-13) */
	// CHANGED: Enabled scaling to match commercial PARDISO behavior
	// Reason: Original likely used scaling by default; improves numerical stability
	iparm[10] = 1;     /* Use scaling (commercial PARDISO likely enabled this) */
	iparm[11] = 0;     /* Conjugate transposed/transpose solve */
	iparm[12] = 0;     /* Maximum weighted matching algorithm is switched-off (default for symmetric) */
	iparm[17] = -1;    /* Output: Number of nonzeros in the factor LU */
	iparm[18] = -1;    /* Output: Mflops for LU factorization */
	// CHANGED: Added iparm[34] = 1 for 0-based indexing
	// Reason: MKL PARDISO uses 0-based indexing by default; original used 1-based
	// and converted arrays with += 1 operations (removed in this version)
	iparm[34] = 1;     /* 0-based indexing (original converted to 1-based, we use 0-based) */

	phase = 11; // Symbolic factorization
	pardiso(pt, &maxfct, &mnum, &mtype, &phase,
		&num, a.data(), ia.data(), ja.data(), &idum, &nrhs,
		iparm, &msglvl, &ddum, &ddum, &error);
	
	if (error != 0) {
		printf("\nERROR during symbolic factorization: %d\n", error);
		exit(1);
	}
}

bool PardisoSolver::factorize()
{
	phase = 22; // Numerical factorization
	pardiso(pt, &maxfct, &mnum, &mtype, &phase,
		&num, a.data(), ia.data(), ja.data(), &idum, &nrhs,
		iparm, &msglvl, &ddum, &ddum, &error);
	return (error == 0);
}


void PardisoSolver::pardiso_solver()
{
	phase = 33; // Back substitution and iterative refinement
	// CHANGED: Set iparm[7] = 1 before solve to match original behavior (commit 3edce12)
	// Reason: Original explicitly set this in phase 33; controls iterative refinement steps
	iparm[7] = 1;       /* Max numbers of iterative refinement steps (matches original) */
	pardiso(pt, &maxfct, &mnum, &mtype, &phase,
		&num, a.data(), ia.data(), ja.data(), &idum, &nrhs,
		iparm, &msglvl, rhs.data(), result.data(), &error);
}

void PardisoSolver::free_numerical_factorization_memory()
{
	phase = 0;                 /* Release numerical factorization memory. */
	pardiso(pt, &maxfct, &mnum, &mtype, &phase,
		&num, &ddum, ia.data(), ja.data(), &idum, &nrhs,
		iparm, &msglvl, &ddum, &ddum, &error);
}
