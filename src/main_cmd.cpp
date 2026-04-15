#include"Parafun.h"
#include<string>
#include<iostream>
#include<fstream>
// CHANGED from commit 3edce12: Platform-specific headers for Linux
// Original (Windows): <io.h>, <direct.h>
// Now (Linux): <unistd.h>, <sys/stat.h>, <sys/types.h>
#include<unistd.h>
#include<sys/stat.h>
#include<sys/types.h>
using namespace std;
int main(int argc, char *argv[])
{
	if (argc < 2)
	{
		cerr << "Syntax: " << argv[0] << " <input mesh>" << endl;
		return -1;
	}
	string path_save="result/";
	// CHANGED from commit 3edce12: Linux-compatible directory functions
	// Original: access(path, 0) and mkdir(path)
	// Now: access(path, F_OK) and mkdir(path, 0777) for POSIX compliance
	if (access(path_save.c_str(), F_OK) != 0)
    {
        mkdir(path_save.c_str(), 0777);
    }
	const string input_mesh = argv[1];

	Parafun parafun_m(input_mesh);

	cout << input_mesh << " parameterization begin ..." << endl;
	parafun_m.run_bpe();
	cout << input_mesh << " parameterization finish !" << endl;

	return 0;
}
