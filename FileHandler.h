class FileHandler {
private:

    char separator = '|';

    string orderFilePath = "orders.txt";

    // 1. countSeparators()
    static int countSeparators(const string &line, char sep) {
        int n = 0;

        for(size_t i = 0; i < line.size(); i++) {
            if(line[i] == sep) {
                n++;
            }
        }

        return n;
    }

public:

    // 2. saveOrders()
    void saveOrders(OrderManager* manager) {
        // Your saveOrders code here
    }

    // 3. loadOrders()
    void loadOrders(OrderManager* manager, UserLinkedList &users) {
        // Your loadOrders code here
    }
};
