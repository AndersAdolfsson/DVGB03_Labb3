#include "algorithm.h"
// queue - defines a queue as a pointer to an array of pointers to nodes
typedef pnode *queue;
// local prototypes
void init_single_source(pnode G, char s);
void relax(pnode u, pnode v, int w);
int Q_insert(queue Q, pnode u, int index);
int Q_is_empty(queue Q, int size);
pnode Q_extract_min(queue Q, int size);
bool Q_exists(queue Q, int qsize, char name);
int name_to_pos(pnode G, char c);
void list_to_matrix(pnode G, double matrix[MAXNODES][MAXNODES]);
//--------------------------------------------------------------------------
// private
//--------------------------------------------------------------------------
static int Q_find_min_index(queue Q, int size)
{
	// precondition: size > 0
	int index = 0;
	for(int i = 1; i<size; i++)
	{
		if(Q[i]->d < Q[index]->d)
			index = i;
	}

	return index;
}

static int Q_add_graph(queue Q, pnode G)
{
	int i = 0;
	for (pnode node = G; !is_empty(node); node = get_next(node))
	{
        i = Q_insert(Q, node, i);
    }

	return i;
}

static void copy_results(pnode G, double *d, char *e)
{
	int i = 0;
	for (pnode node = G; !is_empty(node); node = get_next(node))
	{
        d[i] = get_d(node);
		e[i] = get_pi(node);
		i++;
    }
}

static void prim_relax(pnode u, pnode v, double w, queue Q, int qsize)
{
	if(!Q_exists(Q, qsize, get_name(v)))
		return;

	if (get_d(v) > w)
	{
		set_d(v, w);
		set_pi(v, get_name(u));
	}
}

//--------------------------------------------------------------------------
// init single source, relax and min are to be used by algorithms
//--------------------------------------------------------------------------
void init_single_source(pnode G, char s)
{
	for (pnode node = G; !is_empty(node); node = get_next(node)) {
		if (get_name(node) == s) // start node
			set_d(node, 0);
		else
			set_d(node, INFINITY);
		set_pi(node, '-');
	}
}
void relax(pnode u, pnode v, int w)
{
	if (get_d(v) > (get_d(u) + w)) {
		set_d(v, get_d(u) + w);
		set_pi(v, get_name(u));
	}
}
double min(double a, double b)
{
	return a < b ? a : b;
}
//--------------------------------------------------------------------------
// Q functions - used by other algorithms
//--------------------------------------------------------------------------
int Q_insert(queue Q, pnode u, int index)
{
	Q[index] = u;
	return index + 1;
}
int Q_is_empty(queue Q, int size)
{
	return size == 0;
}
// Q_extract_min: removes and returns the node with the lowest d value
// Precondition: size > 0
// Caller is responsible for decrementing queue size
pnode Q_extract_min(queue Q, int size)
{
	const int min_index = Q_find_min_index(Q, size);
	pnode tmp = Q[min_index];

	for(int i=min_index; i<size-1; i++)
	{
		Q[i] = Q[i+1];
	}

	return tmp;
}
bool Q_exists(queue Q, int qsize, char name)
{
	for(int i=0; i<qsize; i++)
	{
		if(Q[i]->name == name)
			return true;
	}
	return false;
}
//--------------------------------------------------------------------------
// Dijkstra's algorithm, single source shortest path tree generator
// a -> b(1) -> c(5)
// b -> c(2)           --> d: [  0,   1,   3]
// c                       e: [  -,   a,   b]
//--------------------------------------------------------------------------
void dijkstra(pnode G, char s, double *d, char *e)
{
	pnode Q[MAXNODES];
	init_single_source(G, s);
	int size = Q_add_graph(Q, G);

	while(!Q_is_empty(Q, size))
	{
		pnode u = Q_extract_min(Q, size);
		size--;
		for(pedge edge = u->edges; !edge_empty(edge); edge = get_next_edge(edge))
		{
			pnode v = get_node(G, get_to(edge));
			relax(u, v, get_weight(edge));
		}
	}

	copy_results(G, d, e);
}
//--------------------------------------------------------------------------
// Prim's algorithm - Minimum Spanning Tree generator
// start_node: a
// a -> b(1) -> c(5)
// b -> c(2)           --> d: [inf,   1,   2]
// c                       e: [  -,   a,   b]
//--------------------------------------------------------------------------
void prim(pnode G, char start_node, double *d, char *e)
{
	pnode Q[MAXNODES];
	init_single_source(G, start_node);
	int size = Q_add_graph(Q, G);

	while(!Q_is_empty(Q, size))
	{
		pnode u = Q_extract_min(Q, size);
		size--;
		for(pedge edge = u->edges; !edge_empty(edge); edge = get_next_edge(edge))
		{
			pnode v = get_node(G, get_to(edge));
			prim_relax(u, v, get_weight(edge), Q, size);
		}
	}

	set_d(get_node(G, start_node), INFINITY);
	copy_results(G, d, e);
}

//--------------------------------------------------------------------------
// Floyd's algorithm: returns matrix of distances
// a -> b(1)
// |                   |0  |1  |3  |
// b -> c(2)    -->    |INF|0  |2  |
// |                   |INF|INF|0  |
// c
//--------------------------------------------------------------------------
void floyd(pnode G, double W[MAXNODES][MAXNODES])
{
	int size = node_cardinality(G);
	list_to_matrix(G, W);

	for(int i=0; i<size; i++)
	{
		W[i][i] = 0;
	}

	for(int k=0; k<size; k++)
	{
		for(int i=0; i<size; i++)
		{
			for(int j=0; j<size; j++)
			{
				W[i][j] = min(W[i][j], W[i][k] + W[k][j]);
			}
		}
	}
}
//--------------------------------------------------------------------------
// Warshall's algorithm: returns matrix of closures, i.e. if paths exists
// a -> b(1)
// |                   |T  |T  |T  |
// b -> c(2)    -->    |F  |T  |T  |
// |                   |F  |F  |T  |
// c
//--------------------------------------------------------------------------
void warshall(pnode G, double W[MAXNODES][MAXNODES])
{
	int size = node_cardinality(G);
	list_to_matrix(G, W);

	for(int i=0; i<size; i++)
	{
		W[i][i] = 1;
	}

	for(int k=0; k<size; k++)
	{
		for(int i=0; i<size; i++)
		{
			for(int j=0; j<size; j++)
			{
				if(W[i][j] == INFINITY)
				{
					W[i][j] = 0;
				}

				W[i][j] = W[i][j] || (W[i][k] && W[k][j]);
			}
		}
	}
}
