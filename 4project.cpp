#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm> // find
using namespace std;

// =============================
// 레시피 클래스
// =============================
struct Recipe {
    string potionName;
    vector<string> ingredients;

    Recipe() = default;

    Recipe(const string& name, const vector<string>& ingr)
        : potionName(name), ingredients(ingr) {
    }

    void print() const {
        cout << "물약 이름: " << potionName << " | 재료: ";
        for (const auto& ingr : ingredients) {
            cout << ingr << " ";
        }
        cout << "\n";
    }
};

// =============================
// 연금술 공방 관리 클래스
// =============================
class AlchemyWorkshop {
private:
    unordered_map<string, Recipe> recipes;

public:
    void addRecipe(const string& name, const vector<string>& ingredients) {
        recipes[name] = Recipe(name, ingredients);
    }

    void searchByName(const string& name) const {
        if (name.empty()) {
            cout << "[ERROR] 검색어가 비어있습니다.\n";
            return;
        }
        auto it = recipes.find(name);
        if (it != recipes.end()) {
            cout << "[OK] 검색 결과:\n";
            it->second.print();
        }
        else {
            cout << "[ERROR] '" << name << "' 물약을 찾을 수 없습니다.\n";
        }
    }

    void searchByIngredient(const string& ingredient) const {
        if (ingredient.empty()) {
            cout << "[ERROR] 검색어가 비어있습니다.\n";
            return;
        }
        bool found = false;
        for (const auto& [name, recipe] : recipes) {
            if (find(recipe.ingredients.begin(),
                recipe.ingredients.end(),
                ingredient) != recipe.ingredients.end()) {
                if (!found) cout << "[OK] 검색 결과:\n";
                recipe.print();
                found = true;
            }
        }
        if (!found) {
            cout << "[ERROR] '" << ingredient << "' 재료가 포함된 물약을 찾을 수 없습니다.\n";
        }
    }
};

// =============================
// 메인 함수 (테스트용)
// =============================
int main() {
    AlchemyWorkshop workshop;

    // 레시피 등록 (모든 포션에 "물" 추가됨)
    workshop.addRecipe("체력 포션", { "빨간허브", "약초", "물" });
    workshop.addRecipe("마나 포션", { "파란허브", "약초", "물" });
    workshop.addRecipe("포이즌 포션", { "광석", "약초", "물" });
    workshop.addRecipe("스테미나 포션", { "불사조 깃털", "꿀", "물" });

    cout << "=== 이름 검색 테스트 ===\n";
    workshop.searchByName("체력 포션");
    workshop.searchByName("부활 포션");
    workshop.searchByName("");

    cout << "\n=== 재료 검색 테스트 ===\n";
    workshop.searchByIngredient("약초");
    workshop.searchByIngredient("불사조 깃털");
    workshop.searchByIngredient("용의불꽃");
    workshop.searchByIngredient("물");  // ✅ 공통 재료 검색 테스트
    workshop.searchByIngredient("");

    return 0;
}