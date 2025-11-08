#include <iostream>
#include <fstream>

struct Word {
    std::string word;
    int appearance_count = 1;
};

std::string RemoveSrc(std::string initial_str) {
   try {
       int src_index = initial_str.find("src");
       int first_quotes_index = initial_str.find('\"', src_index);
       int second_quotes_index =initial_str.find('\"',first_quotes_index+1);

       if (src_index == std::string::npos || first_quotes_index == std::string::npos || second_quotes_index == std::string::npos)
           throw std::invalid_argument("Invalid string!");

       initial_str.replace(first_quotes_index + 1, second_quotes_index - first_quotes_index - 1, "");
   }
    catch (std::invalid_argument& e) {
        std::cerr << e.what() << std::endl;
    }

    return initial_str;
}
int main() {
    // std::ofstream record_input("UserInput.txt");
    // int empty_input_counter = 0;
    // char buffer_string[1024];
    // while (true) {
    //     std::cin.getline(buffer_string, 1024);
    //     std::string user_input = buffer_string;
    //     if (user_input.length() == 0) {
    //         empty_input_counter++;
    //         if (empty_input_counter == 2) break;
    //     }
    //     else {
    //         empty_input_counter = 0;
    //         record_input << user_input << std::endl;
    //     }
    // }
    //
    // record_input.close();

    // Написать программу, которая меняет местами содержимое двух файлов.
    // std::fstream file_1("File_1.txt", std::ios::in | std::ios::out);
    // std::fstream file_2("File_2.txt", std::ios::in | std::ios::out);
    // std::fstream swap_file("SwapFile.txt", std::ios::in | std::ios::out | std::ios::trunc);
    // std::string current_line;
    //
    // if (file_1 && file_2) {
    //     while (std::getline(file_1, current_line)) {
    //         swap_file << current_line << "\n";
    //     }
    //     file_1.clear();
    //     file_1.seekp(0);
    //     file_1.seekg(0);
    //
    //     while (std::getline(file_2, current_line))
    //         file_1 << current_line << "\n";
    //
    //     file_2.clear();
    //     file_2.seekp(0);
    //     file_2.seekg(0);
    //
    //     swap_file.clear();
    //     swap_file.seekg(0);
    //
    //     while (std::getline(swap_file, current_line))
    //         file_2 << current_line << "\n";
    // }
    // else std::cerr << "File not found";
    //
    // file_1.close();
    // file_2.close();
    // swap_file.close();

    // Написать программу, которая разбивает файл на кусочки указанного размера, а затем создает копию исходного файла из этих кусков
    // std::fstream initial_file{"Task_2_Example_Text.txt"};
    // std::ofstream assembled_file{"Task_2_Example_Text_Copy.txt", std::ios::trunc };
    // std::cout << "Enter partition size: ";
    // int partition_size;
    // std::cin >> partition_size;
    //
    // try {
    //     if (!initial_file.is_open() || !assembled_file.is_open()) throw std::runtime_error("Could not open file");
    //     char c;
    //     int chars_count = 0;
    //     while (initial_file) {
    //         if (initial_file.get(c)) chars_count++;
    //     }
    //
    //     initial_file.clear();
    //     initial_file.seekg(0);
    //
    //     int count_of_partitions = (chars_count + partition_size - 1) / partition_size;
    //     std::string partition[count_of_partitions];
    //     int bytes_read = 0;
    //     int current_partition = 0;
    //     while (initial_file) {
    //         char buffer[1000];
    //         initial_file.read(buffer, partition_size);
    //         bytes_read = initial_file.gcount();
    //         partition[current_partition++] = std::string(buffer, bytes_read);
    //         std::cout << partition[current_partition - 1] << std::endl;
    //     }
    //
    //     for (int i = 0; i < count_of_partitions; i++)
    //         assembled_file << partition[i];
    // }
    // catch (const std::runtime_error& e) {
    //     std::cerr << e.what() << std::endl;
    // }
    //
    // initial_file.close();
    // assembled_file.close();

    // Написать программу, которая удаляет из HTML - файла все картинки(значение атрибута src тега img).
    std::fstream html_file{"HTML_Test_Code.txt"};
    std::ofstream html_file_copy{"HTML_Test_Code_Copy.txt", std::ios::trunc};

    try {
        if (!html_file_copy.is_open() || !html_file.is_open()) throw std::runtime_error("Could not open file!");
        std::string current_line;
        while (html_file) {
            std::getline(html_file, current_line);
            if (current_line.find("src") != std::string::npos)
                html_file_copy << RemoveSrc(current_line) << std::endl;
            else
                html_file_copy << current_line << std::endl;
        }
    }
    catch (std::runtime_error& e) {
        std::cerr << e.what() << std::endl;
    }
    html_file.close();
    html_file_copy.close();

    // Написать программу, которая считывает текст из файла и выводит в другой файл слова из этого текста, расположив их в порядке
    // убывания частоты их появления.При этом для каждого слова необходимо напечатать число его появлений в исходном файле.
    // std::ifstream text_file("Task_4_Example_Text.txt");
    // std::ofstream words_appearance("Task_4_Words_Appearence.txt", std::ios::trunc);
    //
    // try {
    //     if (!text_file.is_open() || !words_appearance.is_open()) throw std::runtime_error("Could not open file!");
    //     std::vector<std::string> words_list;
    //     std::vector<Word> selected_words;
    //
    //     std::string current_word;
    //     while (text_file >> current_word) {
    //         if (current_word.length() > 2) words_list.push_back(current_word);
    //     }
    //
    //     for (std::string &current_word : words_list) {
    //         if (current_word.find(',') != std::string::npos || current_word.find('.') != std::string::npos)
    //             current_word.pop_back();
    //     }
    //
    //     std::sort(words_list.begin(), words_list.end());
    //
    //     for (int i = 0; i < words_list.size(); ++i) {
    //         if (selected_words.empty() || selected_words.back().word != words_list[i]) selected_words.push_back({words_list[i]});
    //         else selected_words.back().appearance_count++;
    //     }
    //
    //     std::sort(selected_words.begin(), selected_words.end(),
    //     [](const Word& a, const Word& b) { return a.appearance_count > b.appearance_count;  });
    //
    //
    //     int current_word_index = 0;
    //     for (int i = 0; i < selected_words.size(); ++i) {
    //         words_appearance << selected_words[current_word_index].word << " - " << selected_words[current_word_index].appearance_count << std::endl;
    //         current_word_index++;
    //     }
    //
    // }
    // catch (std::runtime_error& e) {
    //     std::cerr << e.what() << std::endl;
    // }
    //
    // text_file.close();
    // words_appearance.close();

    return 0;
}
