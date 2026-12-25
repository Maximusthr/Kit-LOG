#include "separation.h"

Back Mback(int node, double **g, int n, vector<bool> &vis){
    vis[node] = true; 

    vector<double> maxback_val(n);
    double cut_val = 0;

    pair<double, int> id_back = {-1, -1};
    for (int j = 0; j < n; j++){
        if (j != node){
            if (j < node) maxback_val[j] = g[j][node];
            else maxback_val[j] = g[node][j];   
        }
        
        if (!vis[j]) {
            if (maxback_val[j] > id_back.first){
                id_back.first = maxback_val[j];
                id_back.second = j;
            }
            cut_val += maxback_val[j];
        }
    }

    assert(id_back.second >= 0);

    double mincut_val = cut_val;
    vector<int> sub = {node};
    vector<int> sub_aux;
    vector<bool> vis_aux = vis;
    
    for (int k = 1; k <= n - 1; k++){
        int idx = id_back.second;
        assert(idx >= 0 && idx < n);

        sub_aux.push_back(idx);
        vis_aux[idx] = true;
        
        // atualizar cut_val
        double sigma_idx = 0.0;
        
        // linha 11 e 12
        id_back = {-1, -1};

        for (int j = 0; j < n; j++){
            if (j != idx){
                if (j < idx) sigma_idx += g[j][idx];
                else sigma_idx += g[idx][j];
            }

            if (!vis_aux[j]) {
                if (j < idx) maxback_val[j] += g[j][idx];
                else maxback_val[j] += g[idx][j];

                if (maxback_val[j] > id_back.first){
                    id_back.first = maxback_val[j];
                    id_back.second = j;
                }
            }
        }

        // linha 10
        // cout << "valor do corte: " << cut_val << "\n";
        // cout << "sigma: " << sigma_idx << "\n";
        // cout << "max_back: " << 2 * maxback_val[idx] << "\n\n";

        cut_val = cut_val + sigma_idx - 2 * maxback_val[idx];

        // cout << "valor do corte depois: " << cut_val << "\n\n";

        // cut_val < 2 (coloca aqui)?
        if (cut_val < mincut_val){
            mincut_val = cut_val;
            // verificar se fica mais pesado ou não
            for (int i = 0; i < (int) sub_aux.size(); i++){
                sub.push_back(sub_aux[i]);
            }
            sub_aux.clear();
        }
    }

    for (int i = 0; i < (int)sub.size(); i++){
        vis[sub[i]] = true;
    }

    // e se o subtour tiver apenas 1 nó? É possível?

    int lst_node = sub[(int)sub.size() - 1];
    int p_node = sub[(int)sub.size() - 2];

    assert((int) sub.size() >= 2);

    // cout << "Sub: ";
    // for (int i = 0; i < sub.size(); i++){
    //     cout << sub[i] << " ";
    // }
    // cout << "\n";
    // cout << sub.size() << "\n";

    return {mincut_val, sub, {p_node, lst_node}};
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

        if (node == -1) {
            cout << subtours.size() << "\n";
            for (int i = 0; i < subtours.size(); i++){
                cout << "Subtour: " << i << "\n";
                for (int j = 0; j < subtours[i].size(); j++){
                    cout << subtours[i][j] << " ";
                }
                cout << "\n";
            }
            return subtours;
        }

        // o cut_val e o {s, t} servem para o min_cut

        Back result = Mback(node, x, n, vis);
        // será que é aqui?
        if (result.cut_val < 2) subtours.push_back(result.nodes);
    }
}

