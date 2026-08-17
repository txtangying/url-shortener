#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <windows.h>  // 添加这行
using namespace std;

// 哈夫曼树结点结构体
struct HuffmanNode {
    int weight;             // 结点权值
    int parent;             // 父结点索引
    int left;               // 左孩子索引
    int right;              // 右孩子索引
    string huffmanCode;     // 哈夫曼编码
    
    // 构造函数
    HuffmanNode(int w = 0) : weight(w), parent(-1), left(-1), right(-1) {}
};

// 哈夫曼树类
class HuffmanTree {
private:
    vector<HuffmanNode> nodes;  // 存储所有结点
    int leafCount;              // 叶子结点数量
    
    // 找到权值最小的两个结点
    void selectTwoMin(int& min1, int& min2, int end) {
        min1 = min2 = -1;
        
        for (int i = 0; i < end; i++) {
            if (nodes[i].parent == -1) {
                if (min1 == -1) {
                    min1 = i;
                } else if (nodes[i].weight < nodes[min1].weight) {
                    min2 = min1;
                    min1 = i;
                } else if (min2 == -1 || nodes[i].weight < nodes[min2].weight) {
                    min2 = i;
                }
            }
        }
        
        if (min1 != -1 && min2 != -1 && nodes[min1].weight > nodes[min2].weight) {
            swap(min1, min2);
        }
    }
    
    // 生成哈夫曼编码
    void generateCodes() {
        for (int i = 0; i < leafCount; i++) {
            int current = i;
            int parent = nodes[current].parent;
            nodes[i].huffmanCode = "";
            
            while (parent != -1) {
                if (nodes[parent].left == current) {
                    nodes[i].huffmanCode = "0" + nodes[i].huffmanCode;
                } else {
                    nodes[i].huffmanCode = "1" + nodes[i].huffmanCode;
                }
                current = parent;
                parent = nodes[current].parent;
            }
        }
    }
    
public:
    // 构建哈夫曼树
    void buildTree() {
        cout << "\n========== 开始构造哈夫曼树 ==========" << endl;
        
        int m = 2 * leafCount - 1;  // 哈夫曼树总结点数
        nodes.resize(m);
        
        // 输入叶子结点权值
        cout << "请输入" << leafCount << "个权值（正整数）: ";
        for (int i = 0; i < leafCount; i++) {
            cin >> nodes[i].weight;
        }
        
        cout << "\n---------- 哈夫曼树构造过程 ----------" << endl;
        
        // 构造哈夫曼树
        for (int i = leafCount; i < m; i++) {
            int min1, min2;
            selectTwoMin(min1, min2, i);
            
            if (min1 != -1 && min2 != -1) {
                // 输出构造过程
                cout << "第" << i - leafCount + 1 << "步合并: "
                     << "结点" << min1 << "(权值" << nodes[min1].weight << ") 和 "
                     << "结点" << min2 << "(权值" << nodes[min2].weight << ")" << endl;
                cout << "  生成新结点" << i << ", 权值 = " 
                     << nodes[min1].weight + nodes[min2].weight << endl;
                
                // 创建新结点
                nodes[i].weight = nodes[min1].weight + nodes[min2].weight;
                nodes[i].left = min1;
                nodes[i].right = min2;
                nodes[min1].parent = i;
                nodes[min2].parent = i;
            }
        }
        
        // 生成哈夫曼编码
        generateCodes();
        
        cout << "========== 哈夫曼树构造完成 ==========" << endl;
    }
    
    // 输出哈夫曼树信息
    void printTreeInfo() {
        cout << "\n========== 哈夫曼树结点信息 ==========" << endl;
        cout << "索引\t权值\t父结点\t左孩子\t右孩子" << endl;
        cout << "------------------------------------" << endl;
        
        for (size_t i = 0; i < nodes.size(); i++) {
            cout << i << "\t" 
                 << nodes[i].weight << "\t"
                 << nodes[i].parent << "\t"
                 << nodes[i].left << "\t"
                 << nodes[i].right << endl;
        }
    }
    
    // 输出哈夫曼编码
    void printHuffmanCodes() {
        cout << "\n========== 哈夫曼编码表 ==========" << endl;
        cout << "权值\t哈夫曼编码" << endl;
        cout << "----------------------" << endl;
        
        for (int i = 0; i < leafCount; i++) {
            cout << nodes[i].weight << "\t" << nodes[i].huffmanCode << endl;
        }
    }
    
    // 设置叶子结点数量
    void setLeafCount(int n) {
        leafCount = n;
    }
    
    // 运行哈夫曼编码程序
    void run() {
        cout << "========== 哈夫曼编码系统 ==========" << endl;
        cout << "请输入叶子结点数量 n: ";
        cin >> leafCount;
        
        if (leafCount <= 0) {
            cout << "叶子结点数量必须为正整数！" << endl;
            return;
        }
        
        if (leafCount == 1) {
            cout << "只有一个结点，编码为: 0" << endl;
            return;
        }
        
        // 构建哈夫曼树
        buildTree();
        
        // 输出结点信息
        printTreeInfo();
        
        // 输出编码结果
        printHuffmanCodes();
    }
};

// 主函数
int main() {
    // 设置控制台输出编码为UTF-8
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    
    HuffmanTree tree;
    tree.run();  // 调用run函数启动程序
    
    cout << "\n========== 程序运行结束 ==========" << endl;
    return 0;
}