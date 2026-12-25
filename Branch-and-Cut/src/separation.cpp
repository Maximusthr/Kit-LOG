#include "separation.h"

Back Mback(int node, double **g, int n, vector<bool> &vis){
    vector<int> subtour;
    subtour.push_back(node);

    vector<bool> vis_aux(n);
    vis_aux[node] = true;

    vector<double> maxback_val(n);
    
    for (int j = 0; j < n; j++){
        if (j < node) maxback_val[j] = g[j][node];
        else maxback_val[j] = g[node][j];   
    }
    
    double cut_val = 0;
    for (int j = 0; j < n; j++){
        if (!vis_aux[j]) cut_val += maxback_val[j];
    }
    double mincut_val = cut_val;
    
    vector<int> sub_aux;
    for (int k = 1; k < n - 1; k++){
        pair<double, int> id = {-1, -1};

        for (int j = 0; j < n; j++){
            if (!vis_aux[j]) {
                if (maxback_val[j] > id.first){
                    id.first = maxback_val[j];
                    id.second = j;
                }
            }
        }

        int idx = id.second;
        assert(idx >= 0 && idx < n);

        sub_aux.push_back(idx);
        vis_aux[idx] = true;
        
        // atualizar cut_val
        double sigma_idx = 0.0;
        for (int j = 0; j < n; j++){
            if (j != idx) {
                if (j < idx) sigma_idx += g[j][idx];
                else sigma_idx += g[idx][j];
            }
        }

        cut_val = cut_val + sigma_idx - 2 * maxback_val[idx];

        for (int j = 0; j < n; j++){
            if (!vis_aux[j]){
                if (j < idx) maxback_val[j] += g[j][idx];
                else maxback_val[j] += g[idx][j];
            }
        }

        // cut_val < 2 (coloca aqui)?
        if (cut_val < mincut_val){
            mincut_val = cut_val;
            // verificar se fica mais pesado ou não
            for (int i = 0; i < (int) sub_aux.size(); i++){
                subtour.push_back(sub_aux[i]);
            }
            sub_aux.clear();
        }
    }

    // e se o subtour tiver apenas 1 nó? É possível?

    if (subtour.size() == 1) return {mincut_val, subtour, {0, 0}};

    int lst_node = subtour[(int)subtour.size() - 1];
    int p_node = subtour[(int)subtour.size() - 2];

    assert((int) subtour.size() >= 2);

    return {mincut_val, subtour, {p_node, lst_node}};
}

vector<vector<int>> MaxBack(double** x, int n) {
    vector<vector<int>> subtours;

    // talvez dê pra fazer melhor pra nao ser O(n)
    // faz um vetor que contem todos os nós
    // e enquanto adiciona no subotour, vai removendo eles
    // dai é só pegar o 1o nó como ponto de partida

    vector<bool> vis(n);

    while(true){

        int node = -1;
        for (int i = 0; i < n; i++){
            if (!vis[i]) {
                node = i;
                break;
            }
        }

        if (node == -1) return subtours;

        // o cut_val e o {s, t} servem para o min_cut

        Back result = Mback(node, x, n, vis);

        if (result.cut_val + EPSILON < 2) {
            subtours.push_back(result.nodes);
            for (int i = 0; i < result.nodes.size(); i++){
                vis[result.nodes[i]] = true;
            }
        }
        else {
            vis[node] = true;
        }
    }
}

