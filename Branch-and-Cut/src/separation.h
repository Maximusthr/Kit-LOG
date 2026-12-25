//---------------------------------------------------------------------------

/***************************************************/
/* Functions prototypes by Prof. Anand Subramanian */
/***************************************************/

#ifndef Separation_H
#define Separation_H

#include <ilcplex/ilocplex.h>
#include <iostream>
#include <fstream>
#include <stdlib.h>
#include <math.h>
#include <list>
#include <vector>
#include <algorithm>
#include <iterator>
#include <pthread.h>
#include <assert.h>

#define EPSILON 0.00000001

using namespace std;

typedef struct{
    vector<int> nodes;
    int id;
    bool is_vertexA;
} vertex_type;

struct Back {
    double cut_val;
    vector<int> nodes;
    pair<int, int> remain;
};

vector <vector<int> > MaxBack(double** x, int n);
vector <vector<int> > MinCut(double** x, int n);

#endif

//---------------------------------------------------------------------------
