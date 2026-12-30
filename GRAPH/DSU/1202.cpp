class Solution {
public:
   
    class dsu{

        public:
        vector<int>parent;
        vector<int>rank;

        dsu(int n){
             parent.resize(n,0);
             rank.resize(n,0);

             for(int i=0;i<n;i++){
                  parent[i]=i;
             }
        }

        void uni(int a,int b){
              
              int parent_a=find(a);
              int parent_b=find(b);

              if(parent_a==parent_b) return ;

              if(rank[parent_a]<rank[parent_b]){
                    parent[parent_a]=parent_b;
                    rank[parent_b]+=1;
              }
              else{
                rank[parent_a]+=1;
                parent[parent_b]=parent_a;
              }
        }

        int find(int x){

            if(parent[x]==x){
                return x;
            }
             
             
             return parent[x]=find(parent[x]);
        }

    };
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {

            dsu ds(s.length());

            int n=s.length();

            unordered_map<int,vector<int>>map;

            for(int i=0;i<pairs.size();i++){
                   int a=pairs[i][0];
                   int b=pairs[i][1];

                   ds.uni(a,b);
            }

            for(int i=0;i<s.length();i++){
                  int root=ds.find(i);

                  map[root].push_back(i);

            }

            for(auto &it:map){
                 
                 vector<int>&answer=it.second;

                 string ans="";

                 for(int i=0;i<answer.size();i++){
                       ans+=s[answer[i]];
                 }

                 sort(ans.begin(),ans.end());

                 for(int k=0;k<answer.size();k++){
                     int idx=answer[k];
                     s[idx]=ans[k];
                 }


            }

            return s;

        
    }
};