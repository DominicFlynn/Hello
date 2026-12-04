#include <iostream>
#include <cstdlib>
#include <cassert>
#include <ctime>
#include <iomanip>

using namespace std;


// Four constants required by the assignment
const int TOTAL_DUELS = 10000;
const double AARON_ACCURACY = 1.0 / 3.0;
const double BOB_ACCURACY = 1.0 / 2.0;
const double CHARLIE_ACCURACY = 1.0;


// Required function prototypes
bool at_least_two_alive(bool A_alive,
                        bool B_alive,
                        bool C_alive);

void Aaron_shoots1(bool& B_alive,
                   bool& C_alive);

void Bob_shoots(bool& A_alive,
                bool& C_alive);

void Charlie_shoots(bool& A_alive,
                    bool& B_alive);

void Aaron_shoots2(bool& B_alive,
                   bool& C_alive);


// Test driver prototypes
void test_at_least_two_alive();

void test_Aaron_shoots1();

void test_Bob_shoots();

void test_Charlie_shoots();

void test_Aaron_shoots2();


// Helper functions
bool hit_target(double probability);

void simulate_strategy1(int& Aaron_wins,
                        int& Bob_wins,
                        int& Charlie_wins);

void simulate_strategy2(int& Aaron_wins,
                        int& Bob_wins,
                        int& Charlie_wins);

void print_results(int Aaron_wins,
                   int Bob_wins,
                   int Charlie_wins);



int main()
{
    srand(time(0));

    cout << "*** Welcome to Duel Simulator ***"
         << endl << endl;


    // Run all five unit tests
    test_at_least_two_alive();
    test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();


    // =====================================
    // STRATEGY 1
    // =====================================

    int Aaron_wins1 = 0;
    int Bob_wins1 = 0;
    int Charlie_wins1 = 0;

    cout << "Ready to test strategy 1 (run "
         << TOTAL_DUELS
         << " times):"
         << endl;

    simulate_strategy1(Aaron_wins1,
                       Bob_wins1,
                       Charlie_wins1);

    print_results(Aaron_wins1,
                  Bob_wins1,
                  Charlie_wins1);


    // =====================================
    // STRATEGY 2
    // =====================================

    int Aaron_wins2 = 0;
    int Bob_wins2 = 0;
    int Charlie_wins2 = 0;

    cout << endl;

    cout << "Ready to test strategy 2 (run "
         << TOTAL_DUELS
         << " times):"
         << endl;

    simulate_strategy2(Aaron_wins2,
                       Bob_wins2,
                       Charlie_wins2);

    print_results(Aaron_wins2,
                  Bob_wins2,
                  Charlie_wins2);


    cout << endl;

    if (Aaron_wins2 > Aaron_wins1)
    {
        cout << "Strategy 2 is better than strategy 1."
             << endl;
    }
    else
    {
        cout << "Strategy 1 is better than strategy 2."
             << endl;
    }


    return 0;
}



// =========================================
// RANDOM HIT FUNCTION
// =========================================

bool hit_target(double probability)
{
    double shot =
        static_cast<double>(rand())
        / (RAND_MAX + 1.0);

    return shot < probability;
}



// =========================================
// AT LEAST TWO ALIVE
// =========================================

bool at_least_two_alive(bool A_alive,
                        bool B_alive,
                        bool C_alive)
{
    int alive_count = 0;

    if (A_alive)
    {
        alive_count++;
    }

    if (B_alive)
    {
        alive_count++;
    }

    if (C_alive)
    {
        alive_count++;
    }

    return alive_count >= 2;
}



// =========================================
// AARON STRATEGY 1
// =========================================

void Aaron_shoots1(bool& B_alive,
                   bool& C_alive)
{
    // Charlie is the best shooter,
    // so Aaron targets Charlie first.
    if (C_alive)
    {
        if (hit_target(AARON_ACCURACY))
        {
            C_alive = false;
        }
    }

    // If Charlie is dead, shoot Bob.
    else if (B_alive)
    {
        if (hit_target(AARON_ACCURACY))
        {
            B_alive = false;
        }
    }
}



// =========================================
// BOB SHOOTS
// =========================================

void Bob_shoots(bool& A_alive,
                bool& C_alive)
{
    // Charlie is the most dangerous.
    if (C_alive)
    {
        if (hit_target(BOB_ACCURACY))
        {
            C_alive = false;
        }
    }

    // If Charlie is dead, Bob shoots Aaron.
    else if (A_alive)
    {
        if (hit_target(BOB_ACCURACY))
        {
            A_alive = false;
        }
    }
}



// =========================================
// CHARLIE SHOOTS
// =========================================

void Charlie_shoots(bool& A_alive,
                    bool& B_alive)
{
    // Bob is more accurate than Aaron,
    // so Charlie shoots Bob first.
    if (B_alive)
    {
        if (hit_target(CHARLIE_ACCURACY))
        {
            B_alive = false;
        }
    }

    // If Bob is dead, Charlie shoots Aaron.
    else if (A_alive)
    {
        if (hit_target(CHARLIE_ACCURACY))
        {
            A_alive = false;
        }
    }
}



// =========================================
// AARON STRATEGY 2
// =========================================

void Aaron_shoots2(bool& B_alive,
                   bool& C_alive)
{
    // Aaron intentionally misses when
    // Bob and Charlie are both alive.
    if (B_alive && C_alive)
    {
        return;
    }

    // If only Charlie is alive,
    // Aaron shoots Charlie.
    if (C_alive)
    {
        if (hit_target(AARON_ACCURACY))
        {
            C_alive = false;
        }
    }

    // If only Bob is alive,
    // Aaron shoots Bob.
    else if (B_alive)
    {
        if (hit_target(AARON_ACCURACY))
        {
            B_alive = false;
        }
    }
}



// =========================================
// UNIT TEST 1
// =========================================

void test_at_least_two_alive()
{
    cout << "Unit Testing 1: Function - "
         << "at_least_two_alive()"
         << endl;

    assert(at_least_two_alive(true, true, true)
           == true);

    assert(at_least_two_alive(false, true, true)
           == true);

    assert(at_least_two_alive(true, false, true)
           == true);

    assert(at_least_two_alive(true, true, false)
           == true);

    assert(at_least_two_alive(false, false, true)
           == false);

    assert(at_least_two_alive(false, true, false)
           == false);

    assert(at_least_two_alive(true, false, false)
           == false);

    assert(at_least_two_alive(false, false, false)
           == false);

    cout << "All cases passed."
         << endl << endl;
}



// =========================================
// UNIT TEST 2
// =========================================

void test_Aaron_shoots1()
{
    cout << "Unit Testing 2: Function - "
         << "Aaron_shoots1()"
         << endl;


    // Bob and Charlie alive.
    // Aaron should target Charlie,
    // so Bob must still be alive.
    bool B_alive = true;
    bool C_alive = true;

    Aaron_shoots1(B_alive, C_alive);

    assert(B_alive == true);


    // Bob dead, Charlie alive.
    B_alive = false;
    C_alive = true;

    Aaron_shoots1(B_alive, C_alive);

    assert(B_alive == false);


    // Bob alive, Charlie dead.
    B_alive = true;
    C_alive = false;

    Aaron_shoots1(B_alive, C_alive);

    assert(C_alive == false);


    cout << "All cases passed."
         << endl << endl;
}



// =========================================
// UNIT TEST 3
// =========================================

void test_Bob_shoots()
{
    cout << "Unit Testing 3: Function - "
         << "Bob_shoots()"
         << endl;


    // Aaron and Charlie alive.
    // Bob targets Charlie.
    bool A_alive = true;
    bool C_alive = true;

    Bob_shoots(A_alive, C_alive);

    assert(A_alive == true);


    // Aaron dead, Charlie alive.
    A_alive = false;
    C_alive = true;

    Bob_shoots(A_alive, C_alive);

    assert(A_alive == false);


    // Aaron alive, Charlie dead.
    A_alive = true;
    C_alive = false;

    Bob_shoots(A_alive, C_alive);

    assert(C_alive == false);


    cout << "All cases passed."
         << endl << endl;
}



// =========================================
// UNIT TEST 4
// =========================================

void test_Charlie_shoots()
{
    cout << "Unit Testing 4: Function - "
         << "Charlie_shoots()"
         << endl;


    // Aaron and Bob alive.
    // Charlie always hits Bob.
    bool A_alive = true;
    bool B_alive = true;

    Charlie_shoots(A_alive, B_alive);

    assert(A_alive == true);
    assert(B_alive == false);


    // Aaron dead, Bob alive.
    A_alive = false;
    B_alive = true;

    Charlie_shoots(A_alive, B_alive);

    assert(B_alive == false);


    // Aaron alive, Bob dead.
    A_alive = true;
    B_alive = false;

    Charlie_shoots(A_alive, B_alive);

    assert(A_alive == false);


    cout << "All cases passed."
         << endl << endl;
}



// =========================================
// UNIT TEST 5
// =========================================

void test_Aaron_shoots2()
{
    cout << "Unit Testing 5: Function - "
         << "Aaron_shoots2()"
         << endl;


    // Both Bob and Charlie alive.
    // Aaron intentionally misses.
    bool B_alive = true;
    bool C_alive = true;

    Aaron_shoots2(B_alive, C_alive);

    assert(B_alive == true);
    assert(C_alive == true);


    // Bob dead, Charlie alive.
    B_alive = false;
    C_alive = true;

    Aaron_shoots2(B_alive, C_alive);

    assert(B_alive == false);


    // Bob alive, Charlie dead.
    B_alive = true;
    C_alive = false;

    Aaron_shoots2(B_alive, C_alive);

    assert(C_alive == false);


    cout << "All cases passed."
         << endl << endl;
}



// =========================================
// SIMULATE STRATEGY 1
// =========================================

void simulate_strategy1(int& Aaron_wins,
                        int& Bob_wins,
                        int& Charlie_wins)
{
    for (int duel = 0;
         duel < TOTAL_DUELS;
         duel++)
    {
        bool A_alive = true;
        bool B_alive = true;
        bool C_alive = true;


        while (at_least_two_alive(A_alive,
                                  B_alive,
                                  C_alive))
        {
            // Aaron's turn
            if (A_alive)
            {
                Aaron_shoots1(B_alive,
                              C_alive);
            }


            // Bob's turn
            if (B_alive &&
                at_least_two_alive(A_alive,
                                   B_alive,
                                   C_alive))
            {
                Bob_shoots(A_alive,
                           C_alive);
            }


            // Charlie's turn
            if (C_alive &&
                at_least_two_alive(A_alive,
                                   B_alive,
                                   C_alive))
            {
                Charlie_shoots(A_alive,
                               B_alive);
            }
        }


        if (A_alive)
        {
            Aaron_wins++;
        }
        else if (B_alive)
        {
            Bob_wins++;
        }
        else
        {
            Charlie_wins++;
        }
    }
}



// =========================================
// SIMULATE STRATEGY 2
// =========================================

void simulate_strategy2(int& Aaron_wins,
                        int& Bob_wins,
                        int& Charlie_wins)
{
    for (int duel = 0;
         duel < TOTAL_DUELS;
         duel++)
    {
        bool A_alive = true;
        bool B_alive = true;
        bool C_alive = true;

        bool Aaron_first_shot = true;


        while (at_least_two_alive(A_alive,
                                  B_alive,
                                  C_alive))
        {
            // Aaron's turn
            if (A_alive)
            {
                if (Aaron_first_shot)
                {
                    // Strategy 2:
                    // intentionally miss first shot.
                    Aaron_shoots2(B_alive,
                                  C_alive);

                    Aaron_first_shot = false;
                }
                else
                {
                    // After the intentional miss,
                    // Aaron uses normal targeting.
                    Aaron_shoots1(B_alive,
                                  C_alive);
                }
            }


            // Bob's turn
            if (B_alive &&
                at_least_two_alive(A_alive,
                                   B_alive,
                                   C_alive))
            {
                Bob_shoots(A_alive,
                           C_alive);
            }


            // Charlie's turn
            if (C_alive &&
                at_least_two_alive(A_alive,
                                   B_alive,
                                   C_alive))
            {
                Charlie_shoots(A_alive,
                               B_alive);
            }
        }


        if (A_alive)
        {
            Aaron_wins++;
        }
        else if (B_alive)
        {
            Bob_wins++;
        }
        else
        {
            Charlie_wins++;
        }
    }
}



// =========================================
// PRINT RESULTS
// =========================================

void print_results(int Aaron_wins,
                   int Bob_wins,
                   int Charlie_wins)
{
    cout << fixed << setprecision(2);


    cout << "Aaron won "
         << Aaron_wins
         << "/"
         << TOTAL_DUELS
         << " duels or "
         << (100.0 * Aaron_wins / TOTAL_DUELS)
         << "%"
         << endl;


    cout << "Bob won "
         << Bob_wins
         << "/"
         << TOTAL_DUELS
         << " duels or "
         << (100.0 * Bob_wins / TOTAL_DUELS)
         << "%"
         << endl;


    cout << "Charlie won "
         << Charlie_wins
         << "/"
         << TOTAL_DUELS
         << " duels or "
         << (100.0 * Charlie_wins / TOTAL_DUELS)
         << "%"
         << endl;
}
