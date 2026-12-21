// Tests of the data of TimePoll.
// Each test is a function that starts with 'test', and uses assert to test.
// Built by TimePollTest.pro
#include <cassert>
#include <chrono>
#include <thread>
#include <iostream>

#include "timepolldata.h"

using ribi::ToolTimePoll::Data;

void test_data_is_a_singleton()
{
  assert(Data::GetInstance());
  assert(Data::GetInstance() == Data::GetInstance());
}

void test_data_starts_without_an_index()
{
  assert(Data::GetInstance()->GetIndex() == -1);
}

void test_data_set_index()
{
  Data::GetInstance()->SetIndex(0);
  assert(Data::GetInstance()->GetIndex() == 0);
}

void test_data_has_times()
{
  assert(!Data::GetInstance()->GetTimes().empty());
  assert(Data::GetInstance()->GetFractions().size() == Data::GetInstance()->GetTimes().size());
}

void test_data_measures_time()
{
  // Spend some time on option 0, then switch to option 1
  std::this_thread::sleep_for(std::chrono::milliseconds(20));
  Data::GetInstance()->SetIndex(1);
  assert(Data::GetInstance()->GetIndex() == 1);
  std::this_thread::sleep_for(std::chrono::milliseconds(20));
  const std::vector<double> fractions = Data::GetInstance()->GetFractions();
  assert(fractions[0] > 0.0);
  assert(fractions[1] > 0.0);
  assert(fractions[0] + fractions[1] + fractions[2] > 0.999);
  assert(fractions[0] + fractions[1] + fractions[2] < 1.001);
}

int main()
{
  test_data_is_a_singleton();
  test_data_starts_without_an_index();
  test_data_set_index();
  test_data_has_times();
  test_data_measures_time();
  std::cout << "All tests passed\n";
}
