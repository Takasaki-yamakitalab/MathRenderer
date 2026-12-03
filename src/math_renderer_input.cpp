#include "MathRenderer/math_renderer.hpp"
#include "MathRenderer/math_renderer_defines.hpp"
#include <deque>
#include <fstream>
#include <CppTools/cpp_tools_binary.hpp>
#include <iostream>

namespace math_renderer {
Token make_token(int type, const std::string& name, const std::vector<std::string>& letters) {
    Token tok;
    tok.type = type;
    tok.m_math_str = name;
    tok.can_be_pointed = true;
    for (int i = 0; i < letters.size(); i++) {
        int id = 0;
        for (id = 0; id < dot_font::LETTER_NUM; id++) {
            if (dot_font::LETTERS[id] == letters[i]) {
                tok.m_letters.push_back(id);
                break;
            }
        }
    }
    return tok;
}

Token make_token(int type, const std::string& name, const std::string& letter) {
    Token tok;
    tok.type = type;
    tok.m_math_str = name;
    tok.can_be_pointed = true;
    int id = 0;
    for (id = 0; id < dot_font::LETTER_NUM; id++) {
        if (dot_font::LETTERS[id] == letter) break;
    }
    tok.m_letters.push_back(id);
    return tok;
}

Token make_token(int type, const std::string& name) {
    Token tok;
    tok.type = type;
    tok.m_math_str = name;
    tok.can_be_pointed = true;
    int id = 0;
    for (id = 0; id < dot_font::LETTER_NUM; id++) {
        if (dot_font::LETTERS[id] == name) break;
    }
    if (name != "{" && name != "}" && name != "[" && name != "]" && name[0] != '\\')
        tok.m_letters.push_back(id);
    return tok;
}

inline std::vector<Token> make_const_down_tokens(
    const std::string& value, const std::vector<std::string>& base, const std::vector<std::string>& sub) {
    auto tk_base = make_token(TK_SYMBOL, value, base);
    tk_base.can_be_pointed = false;
    auto tk_sub = make_token(TK_SYMBOL, "", sub);
    tk_sub.can_be_pointed = false;
    return {
        make_token(TK_DOWN, "\\down"),
        make_token(TK_OPEN_SQUARE, "["),
        tk_base,
        make_token(TK_CLOSE_SQUARE, "]"),
        make_token(TK_OPEN_SQUARE, "["),
        tk_sub,
        make_token(TK_CLOSE_SQUARE, "]")};
}
inline std::vector<Token> make_const_down_tokens(
    const std::string& value, const std::string& base, const std::vector<std::string>& sub) {
    auto tk_base = make_token(TK_SYMBOL, value, base);
    tk_base.can_be_pointed = false;
    auto tk_sub = make_token(TK_SYMBOL, "", sub);
    tk_sub.can_be_pointed = false;
    return {
        make_token(TK_DOWN, "\\down"),
        make_token(TK_OPEN_SQUARE, "["),
        tk_base,
        make_token(TK_CLOSE_SQUARE, "]"),
        make_token(TK_OPEN_SQUARE, "["),
        tk_sub,
        make_token(TK_CLOSE_SQUARE, "]")};
}
inline std::vector<Token> make_const_down_tokens(
    const std::string& value, const std::vector<std::string>& base, const std::string& sub) {
    auto tk_base = make_token(TK_SYMBOL, value, base);
    tk_base.can_be_pointed = false;
    auto tk_sub = make_token(TK_SYMBOL, "", sub);
    tk_sub.can_be_pointed = false;
    return {
        make_token(TK_DOWN, "\\down"),
        make_token(TK_OPEN_SQUARE, "["),
        tk_base,
        make_token(TK_CLOSE_SQUARE, "]"),
        make_token(TK_OPEN_SQUARE, "["),
        tk_sub,
        make_token(TK_CLOSE_SQUARE, "]")};
}
inline std::vector<Token> make_const_down_tokens(
    const std::string& value, const std::string& base, const std::string& sub) {
    auto tk_base = make_token(TK_SYMBOL, value, base);
    tk_base.can_be_pointed = false;
    auto tk_sub = make_token(TK_SYMBOL, "", sub);
    tk_sub.can_be_pointed = false;
    return {
        make_token(TK_DOWN, "\\down"),
        make_token(TK_OPEN_SQUARE, "["),
        tk_base,
        make_token(TK_CLOSE_SQUARE, "]"),
        make_token(TK_OPEN_SQUARE, "["),
        tk_sub,
        make_token(TK_CLOSE_SQUARE, "]")};
}

static std::vector<Token> make_tokens_from_input(const std::string& input) {
    if (input.size() == 0) return {};

    if (input.size() == 1) return {make_token(TK_SYMBOL, input)};

    // ignore special functions
    if (input.find("sf_") == 0) return {};

    if (input.find("mf_") == 0) {
        if (input == "mf_sin") return {make_token(TK_SYMBOL, "@sin", {"s", "i", "n"})};
        if (input == "mf_cos") return {make_token(TK_SYMBOL, "@cos", {"c", "o", "s"})};
        if (input == "mf_tan") return {make_token(TK_SYMBOL, "@tan", {"t", "a", "n"})};
        if (input == "mf_asin") return {make_token(TK_SYMBOL, "@arcsin", {"a", "s", "i", "n"})};
        if (input == "mf_acos") return {make_token(TK_SYMBOL, "@arccos", {"a", "c", "o", "s"})};
        if (input == "mf_atan") return {make_token(TK_SYMBOL, "@arctan", {"a", "t", "a", "n"})};
        if (input == "mf_sinh") return {make_token(TK_SYMBOL, "@sinh", {"s", "i", "n", "h"})};
        if (input == "mf_cosh") return {make_token(TK_SYMBOL, "@cosh", {"c", "o", "s", "h"})};
        if (input == "mf_tanh") return {make_token(TK_SYMBOL, "@tanh", {"t", "a", "n", "h"})};
        if (input == "mf_asinh") return {make_token(TK_SYMBOL, "@arcsinh", {"a", "s", "i", "n", "h"})};
        if (input == "mf_acosh") return {make_token(TK_SYMBOL, "@arccosh", {"a", "c", "o", "s", "h"})};
        if (input == "mf_atanh") return {make_token(TK_SYMBOL, "@arctanh", {"a", "t", "a", "n", "h"})};

        if (input == "mf_exp") return {make_token(TK_SYMBOL, "@exp", {"e", "x", "p"})};
        if (input == "mf_log") return make_const_down_tokens("@log", std::vector<std::string>{"l", "o", "g"}, std::vector<std::string>{"1", "0"});
        if (input == "mf_ln") return make_const_down_tokens("@ln", {"l", "o", "g"}, "e");

        if (input == "mf_gamma") return {make_token(TK_SYMBOL, "@gamma", "Gamma")};

        return {};
    }

    if (input.find("const_") == 0) {
        // constants

        // mathematical constants
        if (input == "const_mt_pi") return {make_token(TK_SYMBOL, "(3.141592653589793238462643383279502884)", "pi")};
        if (input == "const_mt_e") return {make_token(TK_SYMBOL, "(2.718281828459045235360287471352)", "e")};

        // universal constants
        if (input == "const_uc_c_0") return make_const_down_tokens("(299792458)", "c", "0");
        if (input == "const_uc_mu_0") return make_const_down_tokens("(1.25663706127*10^(-6))", "mu", "0");
        if (input == "const_uc_epsilon_0") return make_const_down_tokens("(8.854187818*10^(-12))", "epsilon", "0");
        if (input == "const_uc_Z_0") return make_const_down_tokens("(376.730313412)", "Z", "0");
        if (input == "const_uc_G") return {make_token(TK_SYMBOL, "(6.67430*10^(-11))", "G")};
        if (input == "const_uc_h") return {make_token(TK_SYMBOL, "(6.62607015*10^(-34))", "h")};
        if (input == "const_uc_hbar") return {make_token(TK_SYMBOL, "(1.054571817*10^(-34))", "hbar")};

        // electromagnetic constants
        if (input == "const_em_e") return {make_token(TK_SYMBOL, "(1.602176634*10^(-19))", "e")};
        if (input == "const_em_Phi_0") return make_const_down_tokens("(1.602176634*10^(-19))", "Phi", "0");
        if (input == "const_em_G_0") return make_const_down_tokens("(7.7480917298637*10^(-5))", "G", "0");
        if (input == "const_em_R_0") return make_const_down_tokens("(12906.403729652)", "R", "0");
        if (input == "const_em_K_J") return make_const_down_tokens("(483597.8484*10^(9))", "K", "J");
        if (input == "const_em_R_K") return make_const_down_tokens("(25812.807459305)", "R", "K");
        if (input == "const_em_mu_B") return make_const_down_tokens("(9.2740100657*10^(-24))", "mu", "B");
        if (input == "const_em_mu_N") return make_const_down_tokens("(5.050783739*10^(-27))", "mu", "N");

        // atomic and nuclear physics constants
        if (input == "const_anp_alpha") return {make_token(TK_SYMBOL, "(7.297352564*10^(-3))", "alpha")};
        if (input == "const_anp_R_infty") return make_const_down_tokens("(10973731.568157)", "R", "infty");
        if (input == "const_anp_alpha_0") return make_const_down_tokens("(5.29177210544*10^(-11))", "alpha", "0");
        if (input == "const_anp_E_h") return make_const_down_tokens("(4.3597447222060*10^(-18))", "E", "h");

        if (input == "const_anp_m_e") return make_const_down_tokens("(9.1093837139*10^(-31))", "m", "e");
        if (input == "const_anp_lambda_e") return make_const_down_tokens("(2.42631023538*10^(-12))", "lambda", "e");
        if (input == "const_anp_r_e") return make_const_down_tokens("(2.8179403205*10^(-15))", "r", "e");
        if (input == "const_anp_sigma_e") return make_const_down_tokens("(6.6524587051*10^(-29))", "sigma", "e");
        if (input == "const_anp_mu_e") return make_const_down_tokens("(-9.2847646917*10^(-24))", "mu", "e");
        if (input == "const_anp_g_e") return make_const_down_tokens("(-2.00231930436092)", "g", "e");
        if (input == "const_anp_a_e") return make_const_down_tokens("(1.15965218046*10^(-3))", "a", "e");
        if (input == "const_anp_gamma_e") return make_const_down_tokens("(1.76085962784*10^(11))", "gamma", "e");

        if (input == "const_anp_m_p") return make_const_down_tokens("(1.67262192595*10^(-27))", "m", "p");
        if (input == "const_anp_lambda_p") return make_const_down_tokens("(1.32140985360*10^(-15))", "lambda", "p");
        if (input == "const_anp_mu_p") return make_const_down_tokens("(1.41060679545*10^(-26))", "mu", "p");
        if (input == "const_anp_g_p") return make_const_down_tokens("(5.5856946893)", "g", "p");
        if (input == "const_anp_gamma_p") return make_const_down_tokens("(2.6752215808*10^(8))", "gamma", "p");

        if (input == "const_anp_m_n") return make_const_down_tokens("(1.67492750056*10^(-27))", "m", "n");
        if (input == "const_anp_lambda_n") return make_const_down_tokens("(1.31959090382*10^(-15))", "lambda", "n");
        if (input == "const_anp_mu_n") return make_const_down_tokens("(-9.6623653*10^(-27))", "mu", "n");
        if (input == "const_anp_g_n") return make_const_down_tokens("(-3.82608552)", "g", "n");
        if (input == "const_anp_gamma_n") return make_const_down_tokens("(1.83247174*10^(8))", "gamma", "n");

        // physical and chemical constants
        if (input == "const_pc_k") return {make_token(TK_SYMBOL, "(1.380649*10^(-23))", "k")};
        if (input == "const_pc_N_A") return make_const_down_tokens("(6.02214076*10^(23))", "N", "A");
        if (input == "const_pc_F") return {make_token(TK_SYMBOL, "(96485.33212331)", "F")};
        if (input == "const_pc_R") return {make_token(TK_SYMBOL, "(8.3144626181532)", "R")};
        if (input == "const_pc_m_u") return make_const_down_tokens("(1.66053906892*10^(-27))", "m", "u");
        if (input == "const_pc_M_u") return make_const_down_tokens("(1.00000000105*10^(-3))", "M", "u");

        if (input == "const_pc_V_m") return make_const_down_tokens("(22.41396954*10^(-3))", "V", "m");
        if (input == "const_pc_n_0") return make_const_down_tokens("(2.686780111*10^(25))", "n", "0");

        if (input == "const_pc_sigma") return {make_token(TK_SYMBOL, "(5.6703744191844*10^(-8))", "sigma")};
        if (input == "const_pc_c_1") return make_const_down_tokens("(3.7417718521928*10^(-16))", "c", "1");
        if (input == "const_pc_c_1L") return make_const_down_tokens("(1.1910429723972*10^(-16))", "c", "1L");
        if (input == "const_pc_c_2") return make_const_down_tokens("(1.438776877*10^(-2))", "c", "2");
        if (input == "const_pc_b") return {make_token(TK_SYMBOL, "(2.897771955*10^(-3))", "b")};

        // agreed values
        if (input == "const_av_g") return {make_token(TK_SYMBOL, "(9.80665)", "g")};
        if (input == "const_av_1atm") return {make_token(TK_SYMBOL, "(101325)", {"1", "a", "t", "m"})};

        return {};
    }

    if (input == "dot") return {make_token(TK_SYMBOL, ".")};

    if (input == "open_bracket") return {make_token(TK_OPEN_PARENTHESES, "(", "")};
    if (input == "close_bracket") return {make_token(TK_CLOSE_PARENTHESES, ")", "")};

    // operators
    if (input == "plus") return {make_token(TK_SYMBOL, "+")};
    if (input == "minus") return {make_token(TK_SYMBOL, "-")};
    if (input == "times") return {make_token(TK_SYMBOL, "*", "times")};
    if (input == "div") return {make_token(TK_SYMBOL, "/", "div")};
    if (input == "equal") return {make_token(TK_SYMBOL, "=")};
    if (input == "percent") return {make_token(TK_SYMBOL, "&(0.01)", "%")};
    if (input == "defeq") return {make_token(TK_SYMBOL, ":=")};
    if (input == "eqdef") return {make_token(TK_SYMBOL, "=:")};
    if (input == "lt") return {make_token(TK_SYMBOL, "<")};
    if (input == "gt") return {make_token(TK_SYMBOL, ">")};
    if (input == "le") return {make_token(TK_SYMBOL, "<=")};
    if (input == "ge") return {make_token(TK_SYMBOL, ">=")};
    if (input == "radian") return {make_token(TK_SYMBOL, "&(~radian)", {"r", "a", "d"})};
    if (input == "degree") return {make_token(TK_SYMBOL, "&(~degree)", "deg")};
    if (input == "gradian") return {make_token(TK_SYMBOL, "&(~degree)", {"g", "o", "n"})};

    // greek letters
    for (int i = dot_font::LETTER_CAP_ALPHA; i <= dot_font::LETTER_OMEGA; i++) {
        if (input == dot_font::LETTERS[i]) return {make_token(TK_SYMBOL, "~" + input, input)};
    }

    if (input == "comma") return {make_token(TK_SYMBOL, ",")};
    if (input == "space") return {make_token(TK_SYMBOL, " ")};
    if (input == "ans") return {make_token(TK_SYMBOL, "ans", {"a", "n", "s"})};
    if (input == "preans") return {make_token(TK_SYMBOL, "preans", {"p", "r", "e", "a", "n", "s"})};

    return {};
}

inline Token make_special_function_head_token(const std::string& input) {
    if (input == "sf_up") return make_token(TK_UP, "\\up", "");
    if (input == "sf_down") return make_token(TK_DOWN, "\\down", "");
    if (input == "sf_frac") return make_token(TK_FRAC, "\\frac", "");
    if (input == "sf_sqrt") return make_token(TK_SQRT, "\\sqrt", "");
    if (input == "sf_sum") return make_token(TK_SUM, "\\sum", "Sigma");
    if (input == "sf_prod") return make_token(TK_PROD, "\\prod", "Pi");
    if (input == "sf_int") return make_token(TK_INT, "\\int", "");
    if (input == "sf_diff") return make_token(TK_DIFF, "\\diff", "");
    if (input == "sf_perm") return make_token(TK_PERM, "\\perm", "");
    if (input == "sf_comb") return make_token(TK_COMB, "\\comb", "");
    if (input == "sf_log") return make_token(TK_LOG, "\\log", {"l", "o", "g"});
    if (input == "sf_defunc") return make_token(TK_DEFUNC, "\\defunc", "");
    if (input == "sf_cfunc") return make_token(TK_CFUNC, "\\cfunc", "");
    if (input == "sf_abs") return make_token(TK_ABS, "\\abs", "");
    return Token();
}

inline std::vector<Token> make_special_function_tokens(const std::string& input) {
    if (input.find("sf_") != 0) return {};
    if (input == "sf_sqrt" || input == "sf_abs" || input == "sf_up") {
        return {
            make_special_function_head_token(input),
            make_token(TK_OPEN_BRACE, "{", ""),
            make_token(TK_CLOSE_BRACE, "}", "")};
    }
    if (input == "sf_frac" ||
        input == "sf_perm" ||
        input == "sf_comb" ||
        input == "sf_log" ||
        input == "sf_cfunc" ||
        input == "sf_down") {
        return {
            make_special_function_head_token(input),
            make_token(TK_OPEN_BRACE, "{", ""),
            make_token(TK_CLOSE_BRACE, "}", ""),
            make_token(TK_OPEN_BRACE, "{", ""),
            make_token(TK_CLOSE_BRACE, "}", "")};
    }
    if (input == "sf_diff" || input == "sf_defunc") {
        return {
            make_special_function_head_token(input),
            make_token(TK_OPEN_BRACE, "{", ""),
            make_token(TK_CLOSE_BRACE, "}", ""),
            make_token(TK_OPEN_BRACE, "{", ""),
            make_token(TK_CLOSE_BRACE, "}", ""),
            make_token(TK_OPEN_BRACE, "{", ""),
            make_token(TK_CLOSE_BRACE, "}", "")};
    }
    if (input == "sf_sum" ||
        input == "sf_prod" ||
        input == "sf_int") {
        return {
            make_special_function_head_token(input),
            make_token(TK_OPEN_BRACE, "{", ""),
            make_token(TK_CLOSE_BRACE, "}", ""),
            make_token(TK_OPEN_BRACE, "{", ""),
            make_token(TK_CLOSE_BRACE, "}", ""),
            make_token(TK_OPEN_BRACE, "{", ""),
            make_token(TK_CLOSE_BRACE, "}", ""),
            make_token(TK_OPEN_BRACE, "{", ""),
            make_token(TK_CLOSE_BRACE, "}", "")};
    }
    return {};
}

int find_prev_symbol_start(const std::vector<Token>& tokens, const int cursor) {
    if (cursor == 0) return 0;
    int cur = cursor - 1;
    if (tokens[cur].type == TK_OPEN_PARENTHESES ||
        tokens[cur].type == TK_OPEN_BRACE ||
        tokens[cur].type == TK_OPEN_SQUARE) return cursor;

    if (tokens[cur].m_math_str == "+" ||
        tokens[cur].m_math_str == "-" ||
        tokens[cur].m_math_str == "*" ||
        tokens[cur].m_math_str == "/" ||
        tokens[cur].m_math_str == ":=" ||
        tokens[cur].m_math_str == "=:" ||
        tokens[cur].m_math_str == "?" ||
        tokens[cur].m_math_str == ":" ||
        tokens[cur].m_math_str == "=" ||
        tokens[cur].m_math_str[0] == '@') return cur;

    if (tokens[cur].type == TK_CLOSE_PARENTHESES) {
        // if the cursor is on ')', then the "(***)" is included in the first argument.
        int paren = 0;
        int brace = 0;
        for (; cur > 0; cur--) {
            if (tokens[cur].type == TK_CLOSE_PARENTHESES) paren++;
            if (tokens[cur].type == TK_OPEN_PARENTHESES) paren--;
            if (tokens[cur].type == TK_CLOSE_BRACE) brace++;
            if (tokens[cur].type == TK_OPEN_BRACE) brace--;
            if (paren == 0) break;
            if (brace == 0 && tokens[cur - 1].type == TK_OPEN_BRACE) break;
        }
    }
    else if (tokens[cur].type == TK_CLOSE_BRACE) {
        // if the cursor is on '}', then the "\***{***}{***}...{***}" is included in the first argument.
        int brace = 0;
        for (; cur > 0; cur--) {
            if (tokens[cur].type == TK_CLOSE_BRACE) brace++;
            if (tokens[cur].type == TK_OPEN_BRACE) brace--;
            if (brace == 0 && tokens[cur].m_math_str.size() > 1 && tokens[cur].m_math_str[0] == '\\') break;
        }
    }
    else if (tokens[cur].type == TK_CLOSE_SQUARE) {
        // if the cursor is on ']', the the "\***[***][***]...[***]" is included in the first argument.
        int square = 0;
        for (; cur > 0; cur--) {
            if (tokens[cur].type == TK_CLOSE_SQUARE) square++;
            if (tokens[cur].type == TK_OPEN_SQUARE) square--;
            if (square == 0 && tokens[cur].m_math_str.size() > 1 && tokens[cur].m_math_str[0] == '\\') break;
        }
    }
    else {
        for (cur = cursor - 1; cur > 0; cur--) {
            if (cur == 0 ||
                tokens[cur - 1].m_math_str == "+" ||
                tokens[cur - 1].m_math_str == "-" ||
                tokens[cur - 1].m_math_str == "*" ||
                tokens[cur - 1].m_math_str == "/" ||
                tokens[cur - 1].m_math_str == ":=" ||
                tokens[cur - 1].m_math_str == "=:" ||
                tokens[cur - 1].m_math_str == "?" ||
                tokens[cur - 1].m_math_str == ":" ||
                tokens[cur - 1].m_math_str == "=" ||
                tokens[cur - 1].m_math_str[0] == '@' ||
                tokens[cur - 1].type == TK_OPEN_PARENTHESES ||
                tokens[cur - 1].type == TK_OPEN_BRACE ||
                tokens[cur - 1].type == TK_OPEN_SQUARE ||
                tokens[cur - 1].type == TK_CLOSE_PARENTHESES ||
                tokens[cur - 1].type == TK_CLOSE_BRACE ||
                tokens[cur - 1].type == TK_CLOSE_SQUARE) {
                break;
            }
        }
        int i = cur;
        for (i = cur; i < cursor; i++) {
            if (tokens[i].m_letters.size() != 1) break;
            if (dot_font::LETTER_0 <= tokens[i].m_letters[0] && tokens[i].m_letters[0] <= dot_font::LETTER_9) continue;
            if (tokens[i].m_letters[0] == dot_font::LETTER_PERIOD) continue;
            break;
        }
        if (i != cur && i != cursor) cur = i;
    }
    return cur;
}
int find_prev_term_start(const std::vector<Token>& tokens, const int cursor) {
    if (cursor == 0) return 0;
    int cur = cursor - 1;

    if (tokens[cur].m_math_str == "+" ||
        tokens[cur].m_math_str == "-" ||
        tokens[cur].m_math_str == "*" ||
        tokens[cur].m_math_str == "/" ||
        tokens[cur].m_math_str == ":=" ||
        tokens[cur].m_math_str == "=:" ||
        tokens[cur].m_math_str == "?" ||
        tokens[cur].m_math_str == ":" ||
        tokens[cur].m_math_str == "=" ||
        tokens[cur].m_math_str[0] == '@' ||
        tokens[cur].type == TK_OPEN_PARENTHESES ||
        tokens[cur].type == TK_OPEN_BRACE ||
        tokens[cur].type == TK_OPEN_SQUARE) return cursor;

    cur = find_prev_symbol_start(tokens, cursor);

    if (tokens[cur].type == TK_DOWN) {
        if (tokens[cur + 2].m_math_str[0] == '@') return cursor;
    }
    return cur;
}

int move_cursor_horizontal(const std::vector<Token>& tokens, int& cursor, int dir) {
    if (dir == 0) return 0;
    if (dir > 0) {
        cursor++;
        if (cursor > tokens.size()) {
            cursor = (int)tokens.size();
            return 0;
        }
        while (cursor < tokens.size() && tokens[cursor].type == TK_OPEN_BRACE) {
            // the cursor must not be on '{'
            cursor++;
        }
        while (cursor < tokens.size() && tokens[cursor].type == TK_OPEN_SQUARE) {
            // the cursor must not be on '['
            // if then, move the cursor to the character following the ']'
            // (the cursor must not enter "[]")
            int cnt = 1;
            while (cnt != 0 && cursor < tokens.size() - 1) {
                cursor++;
                if (tokens[cursor].type == TK_OPEN_SQUARE) cnt++;
                if (tokens[cursor].type == TK_CLOSE_SQUARE) cnt--;
                if (cnt < 0) return -1;
            }
            // here, the cursor is on ']'
            cursor++;
        }
    } else if (dir < 0) {
        cursor--;
        if (cursor < 0) {
            cursor = 0;
            return 0;
        }
        while (0 < cursor && cursor < tokens.size() && tokens[cursor].type == TK_OPEN_BRACE) {
            // the cursor must not be on '{'
            cursor--;
        }
        while (0 < cursor && cursor < tokens.size() && tokens[cursor].type == TK_CLOSE_SQUARE) {
            // the cursor must not be on ']'
            // if then, move the cursor to the character before the '['
            // (the cursor must not enter "[]")
            int cnt = 0;
            while (0 < cursor && cursor < tokens.size()) {
                if (tokens[cursor].type == TK_CLOSE_SQUARE) cnt++;
                if (tokens[cursor].type == TK_OPEN_SQUARE) cnt--;
                if (cnt < 0) return -1;
                if (cnt == 0) break;
                cursor--;
            }
            // here, the cursor is on '['
            cursor--;
        }
    }
    if (cursor < 0) cursor = 0;
    if (tokens.size() < cursor) cursor = (int)tokens.size();
    return 0;
}

int insert_input(std::vector<Token>& tokens, int& cursor, const std::string& input) {
    if (input.empty()) return -1;
    if (input.size() == 1 || input.find("sf_") != 0) {
        std::vector<Token> temp = make_tokens_from_input(input);
        if (temp.empty()) return -1;
        tokens.insert(tokens.begin() + cursor, temp.begin(), temp.end());
        cursor += (int)temp.size();
        return 0;
    }

    // here, the input must be special function ("sf_***")
    std::vector<Token> spfunc_tokens = make_special_function_tokens(input);

    int cur = cursor - 1;
    if (cur >= 0 && input == "sf_up" && tokens[cur].type == TK_CLOSE_BRACE) {
        // if the cursor is on '}' of "\up{***}", move cursor left
        int brace = 0;
        for (; cur > 0; cur--) {
            if (tokens[cur].type == TK_CLOSE_BRACE) brace++;
            if (tokens[cur].type == TK_OPEN_BRACE) brace--;
            if (brace == 0 && tokens[cur].type == TK_UP) {
                cursor--;
                return 0;
            }
        }
    }
    if (cursor == 0 ||
        input == "sf_sqrt" ||
        input == "sf_sum" ||
        input == "sf_prod" ||
        input == "sf_int" ||
        input == "sf_diff" ||
        input == "sf_log" ||
        input == "sf_defunc" ||
        input == "sf_cfunc" ||
        input == "sf_abs" ||
        input == "sf_up" ||
        // input == "sf_down" ||
        tokens[cursor - 1].m_math_str == "+" ||
        tokens[cursor - 1].m_math_str == "-" ||
        tokens[cursor - 1].m_math_str == "*" ||
        tokens[cursor - 1].m_math_str == "/" ||
        tokens[cursor - 1].m_math_str[0] == '@' ||
        tokens[cursor - 1].type == TK_OPEN_PARENTHESES ||
        tokens[cursor - 1].type == TK_OPEN_BRACE ||
        tokens[cursor - 1].type == TK_OPEN_SQUARE) {
        // insert the header and empty "{}" directly at the cursor position.
        tokens.insert(tokens.begin() + cursor, spfunc_tokens.begin(), spfunc_tokens.end());
        // move the cursor to the first '}'
        cursor += 2;
        return 0;
    }
    cur = find_prev_term_start(tokens, cursor);

    tokens.insert(tokens.begin() + cursor, spfunc_tokens.begin() + 2, spfunc_tokens.end());
    tokens.insert(tokens.begin() + cur, spfunc_tokens.begin(), spfunc_tokens.begin() + 2);

    cursor += 4;
    return 0;
}

int process_delete_key(std::vector<Token>& tokens, int& cursor) {
    if (cursor == 0) return 0;
    if (tokens[cursor - 1].type == TK_OPEN_BRACE) {
        int brace = 0;
        auto it = tokens.begin() + cursor;
        // erase '{' and '}' that located after the cursor
        while (it != tokens.end()) {
            if (it->type != TK_OPEN_BRACE && it->type != TK_CLOSE_BRACE) {
                it++;
                continue;
            }
            if (it->type == TK_OPEN_BRACE) brace++;
            if (it->type == TK_CLOSE_BRACE) {
                if (brace != 0) {
                    brace--;
                    it++;
                    continue;
                }
                it = tokens.erase(it);  // erase '}'
                // if the next token is not '{', exit the loop
                if (it == tokens.end()) break;
                if (it->type != TK_OPEN_BRACE) break;
                it = tokens.erase(it);  // erase '{'
            }
        }
        // erase '{' and '}' that located before the cursor
        brace = 0;
        int cnt = 0;
        for (it = tokens.begin() + cursor - 1; it != tokens.begin(); it--) {
            if (it->type == TK_CLOSE_BRACE) brace++;
            if (it->type == TK_OPEN_BRACE) {
                if (brace != 0) {
                    brace--;
                    continue;
                }
                it = tokens.erase(it); // erase '{'
                cnt++;
                // if the next token is not '}', exit the loop
                if (it == tokens.begin()) break;
                it--;
                if (it->type != TK_CLOSE_BRACE) break;
                it = tokens.erase(it); // erase '}'
                cnt++;
            }
        }
        if (brace != 0 || it->m_math_str[0] != '\\') return -1;
        it = tokens.erase(it); cnt++;   // erase '\***'
        cursor -= cnt;
        return 0;
    }
    if (tokens[cursor - 1].type == TK_CLOSE_BRACE) {
        int brace = 0;
        int cur;
        for (cur = cursor - 1; cur > 0; cur--) {
            if (tokens[cur].type == TK_OPEN_BRACE) brace--;
            if (tokens[cur].type == TK_CLOSE_BRACE) brace++;
            if (brace == 0 && tokens[cur].m_math_str[0] == '\\') break;
        }
        tokens.erase(tokens.begin() + cur, tokens.begin() + cursor);
        cursor = cur;
        return 0;
    }
    if (tokens[cursor - 1].type == TK_CLOSE_SQUARE) {
        int square = 0;
        int cur;
        for (cur = cursor - 1; cur > 0; cur--) {
            if (tokens[cur].type == TK_OPEN_SQUARE) square--;
            if (tokens[cur].type == TK_CLOSE_SQUARE) square++;
            if (square == 0 && tokens[cur].m_math_str[0] == '\\') break;
        }
        tokens.erase(tokens.begin() + cur, tokens.begin() + cursor);
        cursor = cur;
        return 0;
    }
    cursor--;
    tokens.erase(tokens.begin() + cursor);
    return 0;
}

int process_input(std::vector<Token>& tokens, int& cursor, const std::string& input) {
    if (input == "ac") {
        tokens.clear();
        cursor = 0;
        input_hist_manager(tokens, cursor, "reset");
        return 0;
    }
    if (input == "up" || input == "down") {
        input_hist_manager(tokens, cursor, input);
        return 0;
    }
    if (input == "equal") {
        input_hist_manager(tokens, cursor, input);
        return 1;
    }
    if (input == "plot" || input == "iplot") {
        input_hist_manager(tokens, cursor, "equal");
        return 2;
    }
    if (input == "expand") {
        input_hist_manager(tokens, cursor, "equal");
        return 3;
    }
    if (input == "factor") {
        input_hist_manager(tokens, cursor, "equal");
        return 4;
    }
    if (input == "left") {
        input_hist_manager(tokens, cursor, "reset");
        return move_cursor_horizontal(tokens, cursor, -1);
    }
    if (input == "right") {
        input_hist_manager(tokens, cursor, "reset");
        return move_cursor_horizontal(tokens, cursor, 1);
    }
    if (input == "del") {
        input_hist_manager(tokens, cursor, "reset");
        return process_delete_key(tokens, cursor);
    }
    input_hist_manager(tokens, cursor, "reset");
    return insert_input(tokens, cursor, input);
}

Token read_token(std::istream& is) {
    Token ret;
    cpp_tools::readBinary(is, ret.type);
    size_t math_str_size;
    cpp_tools::readBinary(is, math_str_size);
    for (size_t i = 0; i < math_str_size; i++) {
        char c;
        cpp_tools::readBinary(is, c);
        ret.m_math_str += c;
    }
    size_t letters_size;
    cpp_tools::readBinary(is, letters_size);
    for (size_t i = 0; i < letters_size; i++) {
        int l;
        cpp_tools::readBinary(is, l);
        ret.m_letters.push_back(l);
    }
    cpp_tools::readBinary(is, ret.x);
    cpp_tools::readBinary(is, ret.y);
    cpp_tools::readBinary(is, ret.scale);
    cpp_tools::readBinary(is, ret.can_be_pointed);
    return ret;
}
int read_input_hists(const std::string& path, std::deque<std::vector<Token>>& hist) {
    std::ifstream ifs(path, std::ios::binary);
    if (!ifs.is_open()) return -1;
    uint32_t magic, version;
    cpp_tools::readBinary(ifs, magic);
    if (magic != 0x68697374) {
        std::cerr << "Wrong file!" << std::endl;
        return -1;
    }
    cpp_tools::readBinary(ifs, version);
    if (version != 1) {
        std::cerr << "Wrong version!" << std::endl;
        return -1;
    }
    size_t hist_num;
    cpp_tools::readBinary(ifs, hist_num);
    hist.clear();
    for (size_t i = 0; i < hist_num; i++) {
        size_t hist_size;
        cpp_tools::readBinary(ifs, hist_size);
        std::vector<Token> tokens;
        for (size_t j = 0; j < hist_size; j++) {
            tokens.push_back(read_token(ifs));
        }
        hist.push_back(tokens);
    }
    return 0;
}
void save_token(std::ostream& os, const Token& token) {
    cpp_tools::writeBinary(os, token.type);
    cpp_tools::writeBinary(os, token.m_math_str.size());
    for (char c : token.m_math_str) {
        cpp_tools::writeBinary(os, c);
    }
    cpp_tools::writeBinary(os, token.m_letters.size());
    for (int l : token.m_letters) {
        cpp_tools::writeBinary(os, l);
    }
    cpp_tools::writeBinary(os, token.x);
    cpp_tools::writeBinary(os, token.y);
    cpp_tools::writeBinary(os, token.scale);
    cpp_tools::writeBinary(os, token.can_be_pointed);
}
int save_input_hists(const std::string& path, const std::deque<std::vector<Token>>& hist) {
    std::ofstream ofs(path, std::ios::binary);
    if (!ofs.is_open()) return -1;
    constexpr uint32_t MAGIC = 0x68697374;
    constexpr uint32_t VERSION = 1;
    cpp_tools::writeBinary(ofs, MAGIC);
    cpp_tools::writeBinary(ofs, VERSION);
    size_t num_hist = hist.size();
    cpp_tools::writeBinary(ofs, num_hist);
    for (const auto& h : hist) {
        cpp_tools::writeBinary(ofs, h.size());
        for (const auto& t : h) {
            save_token(ofs, t);
        }
    }
    return 0;
}
int input_hist_manager(std::vector<Token>& tokens, int& cursor, const std::string& input, const std::string& arg) {
    static std::deque<std::vector<Token>> hist;
    static int hist_cursor = 0;
    static int hist_max = 100;
    static std::string path = "";
    static std::vector<Token> cur_input;
    static int cur_cursor;
    if (input == "set_path") {
        path = arg;
        hist_cursor = 0;
        std::deque<std::vector<Token>> ret;
        if (read_input_hists(path, ret) == 0) hist = ret;
        return 0;
    }
    if (input == "save_hist") {
        hist_cursor = 0;
        return save_input_hists(path, hist);
    }
    if (input == "read_hist") {
        hist_cursor = 0;
        std::deque<std::vector<Token>> ret;
        if (read_input_hists(path, ret) == 0) hist = ret;
        return 0;
    }
    if (input == "reset") {
        hist_cursor = 0;
        return 0;
    }
    if (input == "set_memsize") {
        hist_max = cursor;
        hist_cursor = 0;
    }
    if (input == "equal") {
        if (!tokens.empty()) {
            if (hist.empty() || tokens != hist.back())
                hist.push_back(tokens);
        }
        hist_cursor = 0;
    }
    while (hist.size() > hist_max) {
        hist.pop_front();
        hist_cursor = 0;
    }
    if (hist.empty()) {
        hist_cursor = 0;
        return 0;
    }
    if (input == "up") {
        if (hist_cursor == 0) {
            cur_input = tokens;
            cur_cursor = cursor;
        }
        hist_cursor++;
        if (hist_cursor > hist.size()) hist_cursor = (int)hist.size();
        if (hist_cursor != 0) {
            tokens = hist.at(hist.size() - hist_cursor);
            cursor = (int)tokens.size();
        }
    }
    if (input == "down") {
        if (hist_cursor == 0) {
            cur_input = tokens;
            cur_cursor = cursor;
        }
        hist_cursor--;
        if (hist_cursor < 0) hist_cursor = 0;
        if (hist_cursor != 0) {
            tokens = hist.at(hist.size() - hist_cursor);
            cursor = (int)tokens.size();
        }
        if (hist_cursor == 0) {
            tokens = cur_input;
            cursor = cur_cursor;
        }
    }
    return hist_cursor;
}
}  // namespace math_renderer
