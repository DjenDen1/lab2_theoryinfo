#include "node.h"

#include <cstdlib>
#include <fstream>


int countLetter(const std::string& str , char letter)
{
    int count =  0;
    
    for(char index : str)
    {
        if(letter == index)
        {
            count++;
        }
    }

    return count;
}

bool CheckUNIQ_NodecountLetterVector(const std::vector<node*> nodes, char symb)
{
    for(auto node  :  nodes)
    {
        if(node->s == symb)
        {
             return false;
        }
        else
        {
           continue;
        }
    }

    return true;

}

int main()
{
   /*
    std::vector<node*> nodes = {
        new node(0.25, 1),  // z1
        new node(0.19, 2),  // z2
        new node(0.15, 3),  // z3
        new node(0.11, 4),  // z4
        new node(0.09, 5),  // z5
        new node(0.09, 6),  // z6
        new node(0.07, 7),  // z7
        new node(0.05, 8),  // z8
    };
    */
   std::vector<node*> nodes =
   {
    new node(0.25,1),
    new node(0.19,2),
    new node(0.15,3),
    new node(0.11,4),
    new node(0.09,5),
    new node(0.09,6),
    new node(0.07,7),
    new node(0.05,8)
   };
    // Вычисляем энтропию
    double entropy = counting_entropy(nodes);
    std::cout << "Энтропия: " << entropy << std::endl;

    // Строим дерево
    node* root = building_tree(nodes);
    
    // Генерируем коды
    generateCodes(root);

    // Вычисляем среднюю длину
    double avrLength = 0;
    counting_avr_len(root, avrLength);
    std::cout << "Средняя длина: " << avrLength << std::endl;

    // Вычисляем избыточность
    double redundancy = avrLength - entropy;
    std::cout << "Избыточность: " << redundancy << std::endl;

    // Выводим коды
    std::cout << "\nКодовые комбинации:" << std::endl;
    presenting(root);

std::cout << "///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////" <<std::endl;

   std::cout << "программа с работой файла : " << std::endl;


   std::vector<node*> nodes_file;

   std::string line;
   int len;
   std::string check = "";

   std::ifstream file("shennon.txt");
   while (std::getline(file,line))
   {
    check+=line;
   }
    len = check.length();
    std::cout << len << std::endl;

   for(auto index = 0; index < check.length(); index++)
   {
     if(countLetter(check,check[index]) > 0 )
     {
        if(CheckUNIQ_NodecountLetterVector(nodes_file,check[index]) == true)
        {
            double prob_node = static_cast<double>(countLetter(check,check[index]))/check.length();      // static_cast<double>
            node* node_file =  new node(prob_node,nodes_file.size()+1);
            node_file->s = check[index];
            std::cout << node_file->s << " " << node_file ->probability << std::endl;

            nodes_file.push_back(node_file);
        }
        else continue;
     }
     else continue;
   }

   std::vector<node*> node2;
   std::vector<node*> node3;
   std::vector<node*> node4;
   std::vector<node*> node5;
   std::vector<int> find_diff_redundancy;


   double entropy_file = counting_entropy(nodes_file);
   // строим дерево еще раз 

   node* root_file  = building_tree(nodes_file);
   
   generateCodes(root_file);

    double avrLength_file = 0;
    counting_avr_len(root_file, avrLength_file);
    std::cout << "Средняя длина: " << avrLength_file << std::endl;
    std::cout << "Энтропия: " << entropy_file << std::endl;
    // Вычисляем избыточность
    double redundancy_file = avrLength_file - entropy_file;
    std::cout << "Избыточность: " << redundancy_file << std::endl;

    // Выводим коды
    std::cout << "\nКодовые комбинации:" << std::endl;
    presenting(root_file);

    std::cout << "///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////" <<std::endl;

    
    std::vector<node*> nodes_file_2 = buildnode2(nodes_file);
    
    double entropy_file2 = counting_entropy(nodes_file_2);

    node* root_file_2 = building_tree(nodes_file_2);
    generateCodes(root_file_2);

    double avrLength_file_2 = 0;
    counting_avr_len(root_file_2,avrLength_file_2);
    std::cout<< "Средняя длина: "  << avrLength_file_2 << std::endl;
    std::cout<< "Энтропия: "<< entropy_file2 << std::endl;
    // Вычислем избыточность


    double redundancy_file_2 = avrLength_file_2 - entropy_file2;
    std::cout<< "L - H: "  <<avrLength_file_2<<"-"<< entropy_file2<<" = "<< redundancy_file_2 << std::endl;


    // выводим коды

    std::cout << "\nКодовые комбинации (блоки по 2):  " << std::endl;
    presenting(root_file_2);
   
    std::cout << "///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////" <<std::endl;

    std::vector<node*> nodes_file_3 = buildnode3(nodes_file);
    
    double entropy_file3 = counting_entropy(nodes_file_3);

    node* root_file_3 = building_tree(nodes_file_3);
    generateCodes(root_file_3);

    double avrLength_file_3 = 0;
    counting_avr_len(root_file_3,avrLength_file_3);
    std::cout<< "Средняя длина: "  << avrLength_file_3 << std::endl;
    std::cout<< "Энтропия: "<< entropy_file3 << std::endl;
    // Вычислем избыточность
    double redundancy_file_3 = avrLength_file_3 - entropy_file3;
   std::cout<< "L - H: "  <<avrLength_file_3 <<"-"<< entropy_file3<<" = "<< redundancy_file_3 << std::endl;


    // выводим коды

    std::cout << "\nКодовые комбинации(блоки по 3 ): их очень много :(  " << std::endl;
    //presenting(root_file_3);
   
    std::cout << "///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////" <<std::endl;

    std::vector<node*> nodes_file_4 = buildnode4(nodes_file);
    
    double entropy_file4 = counting_entropy(nodes_file_4);

    node* root_file_4 = building_tree(nodes_file_4);
    generateCodes(root_file_4);

    double avrLength_file_4 = 0;
    counting_avr_len(root_file_4,avrLength_file_4);
    std::cout<< "Средняя длина: "  << avrLength_file_4 << std::endl;
    std::cout<< "Энтропия: "<< entropy_file4 << std::endl;
    // Вычислем избыточность
    double redundancy_file_4 = avrLength_file_4 - entropy_file4;
    std::cout<< "L - H: "  <<avrLength_file_4<<"-"<< entropy_file4<<" = "<< redundancy_file_4 << std::endl;

    // выводим коды

    std::cout << "\nКодовые комбинаци (блоки по 4 ): их очень много :(  " << std::endl;
   // presenting(root_file_3);
   
    std::cout << "///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////" <<std::endl;

  std::vector<node*> nodes_file_5 = buildnode5(nodes_file);
    
    double entropy_file5 = counting_entropy(nodes_file_5);

    node* root_file_5 = building_tree(nodes_file_5);
    generateCodes(root_file_5);

    double avrLength_file_5 = 0;
    counting_avr_len(root_file_5,avrLength_file_5);
    std::cout<< "Средняя длина: "  << avrLength_file_5 << std::endl;
    std::cout<< "Энтропия: "<< entropy_file5 << std::endl;
    // Вычислем избыточность
    double redundancy_file_5 = avrLength_file_5 - entropy_file5;
      std::cout<< "L - H: "<<avrLength_file_5<<"-"<< entropy_file5<<" = "<< redundancy_file_5 << std::endl;


    // выводим коды

    std::cout << "\nКодовые комбинации (блоки по 5 ): их очень много :(   " << std::endl;
   // presenting(root_file_5);
   
    std::cout << "///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////" <<std::endl;

    std::cout << "шеннона фано по тремя блоками ( второе задание ) " << std::endl;

    std::vector<node*> nodes_new = {
        new node(0.9,1),
        new node(0.1,2)
    };

    std::vector<node*> nodes_3_new = buildnode3(nodes_new);

    double entropy_file3_new = counting_entropy(nodes_3_new);

    node* root_3_new = building_tree(nodes_3_new);
    generateCodes(root_3_new);

    double avrLength_3_new = 0;
    counting_avr_len(root_3_new,avrLength_3_new);
    std::cout << " Средняя длина: " << avrLength_3_new << std::endl;
    std::cout << " Энтропия: " << entropy_file3_new << std::endl;

    double redundancy_3_new = avrLength_3_new - entropy_file3_new;
       std::cout<< "L - H: "  <<avrLength_3_new<<"-"<< entropy_file3_new<<" = "<< redundancy_3_new<< std::endl;


   std::cout << "\nКодовые комбинации:   " << std::endl;
   presenting(root_3_new);

  std::cout << "///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////" <<std::endl;
    
  std::cout<< "L - H (блоки по 5): "  <<avrLength_file_5<<"-"<< entropy_file5<<" = "<< redundancy_file_5<< std::endl;
  std::cout<< "L - H (блоки по 4): "  <<avrLength_file_4<<"-"<< entropy_file4<<" = "<< redundancy_file_4<< std::endl;
  std::cout<< "L - H (блоки по 3): "  <<avrLength_file_3<<"-"<< entropy_file3<<" = "<< redundancy_file_3<< std::endl;
  std::cout<< "L - H (блоки по 2): "  <<avrLength_file_2<<"-"<< entropy_file2<<" = "<< redundancy_file_2<< std::endl;
  std::cout<< "L - H (блоки по 1): "  <<avrLength_file<<"-"<< entropy_file<<" = "<< redundancy_file<< std::endl;
   return 0;
}