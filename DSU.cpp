#include<bits/stdc++.h>
using namespace std;

class DisjointSet //works on both 0 and 1 based nodes
{
	vector<int> rank,parent,size;

public:

	DisjointSet(int n) //constructor for initializing the vectors
	{
        //rank.resize(n+1,0);
        size.resize(n+1,1);
        parent.resize(n+1);
        for(int i=0;i<=n;i++)
        {
        	parent[i]=i;
        }
	}

	int findUpar(int node) //finding ultimate parent of a node
	{
        if(node == parent[node])
	        return node;
	    return parent[node] = findUpar(parent[node]);
	}

	// void unionByRank(int u, int v)
	// {
	// 	int ulp_u = findUpar(u);
	// 	int ulp_v = findUpar(v);
	// 	if( ulp_u == ulp_v ) return; //they belong to the same component therefore no point of union
    //     if( rank[ulp_u] < rank[ulp_v] )
    //     {
    //     	parent[ulp_u]=ulp_v;
    //     }
    //     else if( rank[ulp_u] > rank[ulp_v] )
    //     {
    //     	parent[ulp_v]=ulp_u;
    //     }
    //     else
    //     {
    //     	parent[ulp_v]=ulp_u;
    //     	rank[ulp_u]++;
    //     }
	// }

	void unionBySize(int u,int v)
	{
		int ulp_u = findUpar(u);
		int ulp_v = findUpar(v);
		if( ulp_u == ulp_v ) return; //they belong to the same component therefore no point of union
        if( size[ulp_u] < size[ulp_v] )
        {
        	parent[ulp_u]=ulp_v;
        	size[ulp_v]+=size[ulp_u];
        }
        else
        {
        	parent[ulp_v]=ulp_u;
        	size[ulp_u]+=size[ulp_v];
        }
	}
};


//Time complexity of DSU is O (4*alpha) where alpha is close to 1 therefore it is constant time
//(and it has big mathematical proof) which is not required 

int main()
{ 
	DisjointSet ds(7); //DS having 7 nodes

	ds.unionBySize(1,2);
	ds.unionBySize(2,3);
	ds.unionBySize(4,5);
	ds.unionBySize(6,7);
	ds.unionBySize(5,6);

	//now query is -> do 3 and 7 belong to same component or not
	if(ds.findUpar(3) == ds.findUpar(7))
	{
		cout<<"same"<<"\n";
	}
	else
	{
		cout<<"Not same"<<"\n";
	}
    

    //now we join them and again ask the same query
    
	ds.unionBySize(3,7);
	//now query is -> do 3 and 7 belong to same component or not
	if(ds.findUpar(3) == ds.findUpar(7))
	{
		cout<<"same"<<"\n";
	}
	else
	{
		cout<<"Not same"<<"\n";
	}
    
    return 0;

}

