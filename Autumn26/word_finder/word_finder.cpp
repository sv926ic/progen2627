#include <iostream>
#include <string>
#include <vector>

void hashtag_grid(const std::vector<std::string> &entered_grid, std::vector<std::string> &solution){
    for(int i = 0; i < entered_grid.size(); i++){
        std::string row;
        for(int j = 0; j < entered_grid[i].size(); j++){
            row.push_back('#');
        }
        solution.push_back(row);
    }
}

bool row_search(const std::vector<std::string> &entered_grid, std::vector<std::string> &solution, const std::string &word){
    int word_len = word.size();
   

    for(int i = 0; i < entered_grid.size(); i++){
        int row_len = entered_grid[i].size();
        
        for(int start_col = 0; start_col <= row_len - word_len; start_col++){
            std::string candidate;
            
            for(int j = 0; j < word_len; j++){
                if(entered_grid[i][start_col + j] == word[j]){
                    candidate.push_back(word[j]);
                }

            }

            if(candidate == word){
                for(int k = 0; k < word_len; k++){
                    solution[i][start_col + k] = candidate[k];
                }
                return true;
            }
        }
    }
    return false;
}

bool col_search(const std::vector<std::string> &entered_grid, std::vector<std::string> &solution, const std::string &word){
    int word_len = word.size();
   

    for(int i = 0; i < entered_grid[0].size(); i++){
        int col_len = entered_grid.size();
        
        for(int start_row = 0; start_row <= col_len - word_len; start_row++){
            std::string candidate;
            
            for(int j = 0; j < word_len; j++){
                if(entered_grid[start_row + j][i] == word[j]){
                    candidate.push_back(word[j]);
                }

            }

            if(candidate == word){
                for(int k = 0; k < word_len; k++){
                    solution[start_row + k][i] = candidate[k];
                }
                return true;
            }
        }
    }
    return false;
}

void find_words(const std::vector<std::string> &grid, const std::vector<std::string> &words, std::vector<std::string> &solution, std::vector<std::string> &not_found){
    solution.clear();
    not_found.clear();
    hashtag_grid(grid, solution);
    
    for(int i = 0; i < words.size(); i++){
        bool found_row = row_search(grid, solution, words[i]);
        bool found_col = false;
        if(!found_row){
            found_col = col_search(grid, solution, words[i]);
        }
        if(!found_row && !found_col){
            not_found.push_back(words[i]);
        }
    }
    
}

int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

}