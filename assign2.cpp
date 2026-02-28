/*
 * Student: Jindong Wang
 * Student ID: 11072535
 * Course: PHYS30762 / 63762
 * Topic: Course Marks Data (Assignment 2 - Course Marks Data)
 * Date: 28/02/2026
 *
 * ==========================
 * Aim of the program 
 * ==========================
 *
 * This program reads a dataset of course marks from a text file ("course_marks.dat"),
 * where each row represents one course result consisting of:
 *   (1) a numerical mark (continuous variable),
 *   (2) a course code (categorical identifier with an embedded year),
 *   (3) a course title (categorical label).
 *
 * The program:
 *   1) Loads the observed sample of marks into memory (vector of entries).
 *   2) Reports the sample size N (number of observations).
 *   3) Displays all raw observations (a full data listing).
 *   4) Computes descriptive statistics for the sample:
 *        - sample mean μ = (1/N) Σ x_i
 *        - sample standard deviation s = sqrt( (1/(N-1)) Σ (x_i - μ)^2 )  [unbiased estimator]
 *        - standard error of the mean SE = s / sqrt(N)
 *   5) Allows the user to subset the dataset by academic year (derived from course code),
 *      then computes the same statistics for that subset.
 *   6) Optionally sorts the subset (by course name or by mark, ascending/descending),
 *      which is useful for ranking or systematic display, while keeping the
 *      statistical calculations unchanged.
 *
 * The overall purpose is to demonstrate good statistical workflow:
 *   data import -> data storage -> descriptive statistics -> subsetting -> reporting.
 */

#include <iostream>   // For input/output streams: std::cout, std::cin
#include <fstream>    // For file input: std::ifstream
#include <sstream>    // For parsing lines: std::stringstream
#include <vector>     // For dynamic array container: std::vector
#include <string>     // For text storage: std::string
#include <cmath>      // For sqrt in standard deviation and standard error
#include <algorithm>  // For sorting: std::sort
#include <iomanip>    // For formatted printing: setw, fixed, setprecision

// ------------------------------------------------------------
// Data structure: one row in the dataset
// ------------------------------------------------------------
// Each Entry corresponds to one observation of a student's mark for one course.
struct Entry {
    double mark;        // The measured score (x_i), e.g. 65.6
    int code;           // Course identifier, e.g. 10121 (year is embedded)
    std::string course; // Course name (can contain spaces)
    int year;           // Derived variable: academic year inferred from code/10000
};

// ------------------------------------------------------------
// Function: trim
// ------------------------------------------------------------
/*
 * Purpose:
 *   Removes leading and trailing whitespace from a string.
 * Statistical meaning:
 *   This is a "data cleaning" utility: raw text input may contain extra spaces
 *   which should not be treated as part of the actual course name or token.
 *
 * Input:
 *   s (const std::string&): raw string possibly containing spaces, tabs, newlines.
 *
 * Output:
 *   std::string: cleaned string with whitespace removed from both ends.
 *
 * Method:
 *   - find_first_not_of: locate first non-whitespace character index
 *   - find_last_not_of : locate last non-whitespace character index
 *   - substr: return the slice between them
 */
static std::string trim(const std::string& s) {
    std::size_t a = s.find_first_not_of(" \t\r\n"); // locate first non-space/tab/newline
    if (a == std::string::npos) return "";         // if none found, string is all whitespace
    std::size_t b = s.find_last_not_of(" \t\r\n");  // locate last non-space/tab/newline
    return s.substr(a, b - a + 1);                  // return substring from a to b inclusive
}

// ------------------------------------------------------------
// Function: print_table
// ------------------------------------------------------------
/*
 * Purpose:
 *   Displays a formatted table of entries so the user can inspect the dataset.
 * Statistical meaning:
 *   This is "raw data reporting" (the sample values), essential for verifying
 *   correct data import and enabling transparency of analysis.
 *
 * Input:
 *   v (const std::vector<Entry>&): a collection of observations to display.
 *   title (const std::string&): a label describing which dataset is printed
 *                               (e.g., full sample or year subset).
 *
 * Output:
 *   (No return value) Prints to standard output.
 *
 * Method:
 *   Uses fixed-width columns:
 *     Year | Code | Mark | Course
 *   Placing course last prevents misalignment due to long course titles.
 */
static void print_table(const std::vector<Entry>& v, const std::string& title) {
    std::cout << "\n" << title << " (" << v.size() << " entries)\n"; // print dataset label & N

    // Print header row with fixed column widths
    std::cout << std::left
              << std::setw(6)  << "Year"   
              << std::setw(8)  << "Code"   
              << std::setw(8)  << "Mark"   
              << "Course\n";              

    // Print a separator line for readability
    std::cout << std::string(6 + 8 + 8 + 40, '-') << "\n";

    // Use one decimal place to match the dataset style (e.g., 65.6)
    std::cout << std::fixed << std::setprecision(1);

    // Print each observation row
    for (const auto& e : v) {
        std::cout << std::left
                  << std::setw(6) << e.year     
                  << std::setw(8) << e.code     
                  << std::setw(8) << e.mark     
                  << e.course << "\n";          
    }
}

// ------------------------------------------------------------
// Function: print_stats
// ------------------------------------------------------------
/*
 * Purpose:
 *   Computes and prints descriptive statistics for a set of marks.
 *
 * Statistical meaning:
 *   Given a sample of marks x_1, x_2, ..., x_N, the function calculates:
 *
 *   (1) Sample size:
 *       N = number of observations
 *
 *   (2) Sample mean:
 *       μ = (1/N) Σ x_i
 *
 *   (3) Sample standard deviation (unbiased estimator using N-1):
 *       s = sqrt( (1/(N-1)) Σ (x_i - μ)^2 )
 *       This uses Bessel’s correction (N-1) so s estimates population σ.
 *
 *   (4) Standard error of the mean:
 *       SE = s / sqrt(N)
 *       SE quantifies uncertainty in the estimated mean given finite sample size.
 *
 * Input:
 *   v (const std::vector<Entry>&): dataset whose marks are analysed.
 *   title (const std::string&): label describing which dataset stats apply to.
 *
 * Output:
 *   (No return value) Prints mean, SD, SE to standard output.
 */
static void print_stats(const std::vector<Entry>& v, const std::string& title) {
    std::cout << "\n" << title << "\n";               

    int N = static_cast<int>(v.size());               // convert vector size to integer N
    if (N == 0) {                                     
        std::cout << "No data.\n";
        return;                                       // cannot compute stats if no data
    }

    // --------- Compute mean μ = (1/N) Σ x_i ----------
    double sum = 0.0;                                 
    for (const auto& e : v) sum += e.mark;            
    double mean = sum / N;                           

    // --------- Compute sample SD s ----------
    double sd = 0.0;                                  
    if (N >= 2) {                                     // need at least 2 points for SD
        double sq = 0.0;                              // accumulator for Σ (x_i - μ)^2
        for (const auto& e : v) {                     
            double d = e.mark - mean;                 // deviation from mean: (x_i - μ)
            sq += d * d;                              // add squared deviation
        }
        sd = std::sqrt(sq / (N - 1));                 // Bessel correction: divide by (N-1)
    }

    // --------- Compute SE = s / sqrt(N) ----------
    double se = sd / std::sqrt(static_cast<double>(N)); // standard error of mean

    // Print results with enough precision for statistics reporting
    std::cout << "N = " << N << "\n";
    std::cout << std::fixed << std::setprecision(4);
    std::cout << "Mean = " << mean << "\n";
    std::cout << "Standard deviation (N-1) = " << sd << "\n";
    std::cout << "Standard error = " << se << "\n";
}

// ------------------------------------------------------------
// Function: ask_year
// ------------------------------------------------------------
/*
 * Purpose:
 *   Asks the user which academic year they want to analyse, and validates input.
 * Statistical meaning:
 *   This controls subsetting of the dataset (stratifying the sample by year).
 *
 * Input:
 *   (No direct parameters) Reads from user input (keyboard).
 *
 * Output:
 *   int: a valid year integer (e.g. 1, 2, 3) after repeated validation.
 *
 * Method:
 *   - read full line using getline to prevent leftover characters issues
 *   - trim the input
 *   - try converting to integer via stoi
 *   - if invalid -> prompt again
 */
static int ask_year() {
    while (true) { // loop continues until valid year is returned
        std::cout << "\nWhich year would you like to display? (Enter 1, 2, or 3): ";

        std::string input;                     // stores full line user typed
        std::getline(std::cin, input);         // read entire line (safe input)
        input = trim(input);                   // remove extra whitespace

        try {
            int y = std::stoi(input);          // attempt to parse year from text
            if (y >= 1 && y <= 9) return y;    // accept reasonable integer year values
        } catch (...) {
            // if stoi fails (non-numeric), we do nothing here and re-ask below
        }

        std::cout << "Invalid input. Please enter ONE integer like 1 or 2 or 3.\n";
    }
}

// ------------------------------------------------------------
// Function: ask_choice
// ------------------------------------------------------------
/*
 * Purpose:
 *   Asks the user to enter ONE character from a set of allowed characters.
 *   Re-asks the question until the input is valid.
 *
 * Statistical meaning:
 *   Controls display/ranking order. Sorting does not change the statistics,
 *   but helps interpret and present results (e.g. ranking by score).
 *
 * Input:
 *   prompt (const std::string&): question text shown to user.
 *   allowed (const std::string&): list of accepted characters, e.g. "YyNn".
 *
 * Output:
 *   char: the valid character typed by the user.
 *
 * Validation rule:
 *   - input must be exactly one character after trimming
 *   - that character must appear in allowed
 */
static char ask_choice(const std::string& prompt, const std::string& allowed) {
    while (true) {                               // repeat until valid input is returned
        std::cout << prompt;                     
        std::string ans;                         // store full user line
        std::getline(std::cin, ans);             // read entire line 
        ans = trim(ans);                         // remove surrounding whitespace

        if (ans.size() == 1) {                   // require exactly one character
            char c = ans[0];                     // take that single character
            if (allowed.find(c) != std::string::npos) { // check if c is in allowed set
                return c;                        // valid input -> return it
            }
        }

        // If we reach here, input was invalid -> explain and re-ask
        std::cout << "Invalid input. Please enter one of: ";
        for (char c : allowed) std::cout << c << " ";
        std::cout << "\n";
    }
}

int main() {
    // ============================================================
    // 1) Read file into vector (data import + storage)
    // ============================================================

    std::ifstream fin("course_marks.dat");           
    if (!fin) {                                      // check if file opened successfully
        std::cout << "Error: cannot open course_marks.dat\n";
        return 1;                                    
    }

    std::vector<Entry> data;                         // container for all observations
    std::string line;                                // stores one file line at a time

    while (std::getline(fin, line)) {                // read file line-by-line
        line = trim(line);                           // clean line edges
        if (line.empty()) continue;                  // skip empty lines

        std::stringstream ss(line);                  // convert line into a stream for parsing

        Entry e{};                                   

        // Read first two columns: mark (double) and code (int)
        // If parsing fails, skip this line to avoid corrupt data.
        if (!(ss >> e.mark >> e.code)) continue;

        // Remaining part of the line is the course name (may contain spaces)
        std::getline(ss, e.course);                  // read the rest of the line
        e.course = trim(e.course);                   // remove leading space before course name

        // Infer academic year from course code:
        // 10121 / 10000 = 1, 20101 / 10000 = 2, 30762 / 10000 = 3, etc.
        e.year = e.code / 10000;

        data.push_back(e);                           // store observation into vector
    }

    // ============================================================
    // 2) Required outputs: N, full list, overall descriptive stats
    // ============================================================

    std::cout << "Number of data entries: " << data.size() << "\n"; 
    print_table(data, "Full list");                                 // display all observations
    print_stats(data, "Overall statistics");                        // compute μ, s, SE for full sample

    // ============================================================
    // 3) Ask user year and subset dataset (stratified analysis)
    // ============================================================

    int year_choice = ask_year();                    // obtain validated year from user

    std::vector<Entry> year_data;                    
    for (const auto& e : data) {                     // iterate through full dataset
        if (e.year == year_choice) year_data.push_back(e); // include if year matches
    }

    if (year_data.empty()) {                         // if no observations in that year
        std::cout << "No courses found for year " << year_choice << ".\n";
        return 0;                                    
    }

    // ============================================================
    // 4) Sorting control: user decides whether to sort or not
    // ============================================================

    // Ask question 2: do you want any sorting? Y/N
    // If user chooses N, we skip the sorting-type and sorting-order questions.
    char sort_yesno = ask_choice("\nDo you want to sort the courses? (Y/N): ", "YyNn");

    if (sort_yesno == 'Y' || sort_yesno == 'y') {
        // Ask question 3: sorting method (by course name or by score)
        char sort_type = ask_choice("Sort by Course name (C) or Score (S)?: ", "CcSs");

        // Ask question 4: sort direction (ascending or descending)
        char sort_order = ask_choice("Ascending (A) or Descending (D)?: ", "AaDd");

        bool descending = (sort_order == 'D' || sort_order == 'd'); // interpret ordering choice

        // Apply sorting according to choices.
        // Sorting changes ONLY the display order, not the statistical values.
        if (sort_type == 'C' || sort_type == 'c') {
            // Sort by course name alphabetically
            if (!descending) {
                std::sort(year_data.begin(), year_data.end(),
                          [](const Entry& a, const Entry& b) { return a.course < b.course; });
            } else {
                std::sort(year_data.begin(), year_data.end(),
                          [](const Entry& a, const Entry& b) { return a.course > b.course; });
            }
        } else {
            // Sort by score (rank courses by mark)
            if (!descending) {
                std::sort(year_data.begin(), year_data.end(),
                          [](const Entry& a, const Entry& b) { return a.mark < b.mark; });
            } else {
                std::sort(year_data.begin(), year_data.end(),
                          [](const Entry& a, const Entry& b) { return a.mark > b.mark; });
            }
        }
    }

    // ============================================================
    // 5) Print the year subset list and year subset statistics
    // ============================================================

    print_table(year_data, "Courses for chosen year");  // display filtered (and optionally sorted) subset
    print_stats(year_data, "Year statistics");          // compute μ, s, SE for that year subset

    return 0; 
}