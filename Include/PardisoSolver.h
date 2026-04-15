#pragma once

// CHANGED from commit 3edce12: Updated headers for C++ standard compliance
// Original used: <stdio.h>, <stdlib.h>, <math.h>
// Now using C++ equivalents: <cstdio>, <cstdlib>, <cmath>
#include <vector>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <iostream>

using namespace std;

// CHANGED from commit 3edce12: Switched from commercial PARDISO to MKL PARDISO
// Original declared: pardisoinit, pardiso_chkmatrix, pardiso_chkvec, pardiso_printstats
// MKL PARDISO only needs the main pardiso() function with different signature
extern "C" {
	/* MKL PARDISO prototype. */
	void pardiso(void *, const int *, const int *, const int *, const int *, const int *,
		const double *, const int *, const int *, int *, const int *, int *,
		const int *, double *, double *, int *);
}

class PardisoSolver
{
public:
	PardisoSolver();
	~PardisoSolver();
	
	void pardiso_init();
	bool factorize();
	void pardiso_solver();
	void free_numerical_factorization_memory();

	 vector<double> result;

	 vector<int> ia;
	 vector<int> ja;
	 vector<double> a;
	 vector<double> rhs;

	 int nnz;
	 int num;

protected:
	// CHANGED from commit 3edce12: Simplified member variables for MKL PARDISO
	// Removed: dparm[], solver, is_symmetric, is_upper_half, var, i, k
	// Reason: MKL PARDISO doesn't use dparm; other variables were unused or unnecessary
	int mtype;       /* Matrix Type */
	void *pt[64];
	int iparm[64];
	int maxfct, mnum, phase, error, msglvl, nrhs;
	int num_procs;
	double ddum;
	int idum;
};
