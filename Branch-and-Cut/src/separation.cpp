#include "separation.h"

Back Mback(int node, double **g, int n, int sz, vector<bool> &pode){
    vector<int> subtour;
    subtour.push_back(node);

    vector<bool> vis_aux(n);
    vis_aux[node] = true;

    vector<double> maxback_val(n);
    
    double cut_val = 0;

    pair<double, int> id = {-1, -1};

    for (int j = 0; j < n; j++){
        // shrink
        if (!pode[j]) continue;

        if (j < node) maxback_val[j] = g[j][node];
        else maxback_val[j] = g[node][j];   

        if (!vis_aux[j]) {
            cut_val += maxback_val[j];
            if (maxback_val[j] > id.first){
                id.first = maxback_val[j];
                id.second = j;
            }
        }
    }
    
    double mincut_val = cut_val;
    
    vector<int> sub_aux;
    // aqui é pra ser a quantidade de vertices disponiveis
    for (int k = 1; k < sz - 1; k++){
        int idx = id.second;
        assert(idx >= 0 && idx < n);

        sub_aux.push_back(idx);
        vis_aux[idx] = true;
        
        id = {-1, -1};

        // atualizar cut_val
        double sigma_idx = 0.0;

        for (int j = 0; j < n; j++){
            // nós do shrink
            if (!pode[j]) continue;

            if (j != idx) {
                if (j < idx) {
                    sigma_idx += g[j][idx];
                    maxback_val[j] += g[j][idx];
                }
                else {
                    sigma_idx += g[idx][j];
                    maxback_val[j] += g[idx][j];
                }

                if (!vis_aux[j]) {
                    if (maxback_val[j] > id.first){
                        id.first = maxback_val[j];
                        id.second = j;
                    }
                }
            }
        }

        cut_val = cut_val + sigma_idx - 2 * maxback_val[idx];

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

    int lst_node = subtour.back();
    int p_node = subtour[(int)subtour.size() - 2];

    assert((int) subtour.size() >= 2);

    return {mincut_val, subtour, {p_node, lst_node}};
}

vector<vector<int>> MaxBack(double** x, int n) {
    vector<vector<int>> subtours;

    vector<bool> vis(n);
    vector<bool> pode(n, 1);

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

        Back result = Mback(node, x, n, n, pode);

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

void Shrink(double **x, pair<int, int> last, int n, vector<bool> &pode){
    auto [s, t] = last;

    // cout << t << "\n\n";
    pode[t] = false;

    for (int i = 0; i < n; i++){
        if (i == s || i == t || !pode[i]) continue;

        if (i < s){
            if (i < t){
                x[i][s] += x[i][t];
            }
            else {
                x[i][s] += x[t][i];
            }
        }
        else {
            if (i < t){
                x[s][i] += x[i][t];
            }
            else {
                x[s][i] += x[t][i];
            }
        }
    }
}

vector<vector<int>> MinCut(double** x, int n){
    double mincut_val = 2e9;
    // vector<int> subtour;
    vector<vector<int>> subtour;
    vector<bool> pode(n, 1);
    int sz = n;

    for (int k = 0; k < n - 1; k++){
        // 0 indexado
        // nós que não sofreram o shrink
        int node = 0;
        for (int i = 0; i < n; i++){
            if (pode[i]) {
                node = i;
                break;
            }
        }

        Back result = Mback(node, x, n, sz, pode);
        // assert(result.nodes.size() > 1);
        if (result.nodes.size() == 1) break;

        double cut_val = result.cut_val;
        auto [s, t] = result.remain;

        if (cut_val < mincut_val){
            mincut_val = cut_val;
            // S = t?
            if (cut_val + EPSILON < 2){
                subtour.push_back(result.nodes);
            }
        }

        Shrink(x, {s, t}, n, pode);
        sz--;
    }

    // tá certo?
    if (mincut_val + EPSILON < 2){
        // return {subtour};
        return subtour;
    }
    return {};
}