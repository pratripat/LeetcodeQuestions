class Cashier {
public:
    int c;
    int n;
    double dsc;
    unordered_map<int, int> getamount;

    Cashier(int m, int discount, vector<int>& products, vector<int>& prices) {
        c = 1;
        n = m;
        dsc = discount * 0.01;
        getamount.clear();
        for (int i = 0; i < products.size(); i++) {
            getamount[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        double cost = 0;
        for (int i = 0; i < product.size(); i++) {
            cost += 1LL * amount[i] * getamount[product[i]];
        }

        if (c == n) {
            cost -= cost * dsc;
            c = 0;
        }
        
        c++;
        return cost;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */