# Test Cases - Airport Boarding Desk

Run a test from the project folder (cmd):

```
out\x64\Debug\AirportBoardingDesk.exe < Tests\test1_passengers_bst_input.txt
```

The real output of each run is saved in the matching `_output.txt` file.
The "Actual result" column is taken from these saved outputs.
**Normal** = normal use, **Edge** = empty / full / duplicate / missing / wrong input.

| # | Test | Type | Input (menu option) | Expected result | Actual result | Pass/Fail |
|---|------|------|---------------------|-----------------|---------------|-----------|
| 1 | Display passes when BST is empty | Edge | 5 | "No boarding passes" | "No boarding passes" | Pass |
| 2 | Add passes 50,30,70,20,40,60,99 | Normal | 1 | All 7 added | "Boarding pass added" 7 times | Pass |
| 3 | Invalid seat (99Z) | Edge | 1 -> 99Z | "Seat must be a row number and a letter A-F" | "Seat must be a row number and a letter A-F" | Pass |
| 4 | Seat already taken on the same flight | Edge | 1 -> 12A | "This seat is taken on this flight" | "This seat is taken on this flight" | Pass |
| 5 | Flight number does not exist | Edge | 1 -> XX999 | "Flight not found" | "Flight not found" | Pass |
| 6 | Duplicate boarding pass ID | Edge | 1 -> 30 | "This ID already exists" | "This ID already exists" | Pass |
| 7 | Letters / negative ID | Edge | 1 -> abc, -5 | "Invalid input", then "ID must be positive" | "Invalid input, enter a number", "ID must be positive" | Pass |
| 8 | Lowercase flight number accepted | Normal | 1 -> ms100 | Saved as MS100 | Flight: MS100 | Pass |
| 9 | Inorder / Preorder / Postorder | Normal | 5 | Inorder sorted 20..99, pre starts with 50, post ends with 50 | Inorder 20,30,40,50,60,70,99; Preorder starts 50; Postorder ends 50 | Pass |
| 10 | Search pass found / not found | Normal / Edge | 2 -> 40, 2 -> 500 | Pass and its flight shown / "Boarding pass not found" | ID 40 + flight MS100 shown / "Boarding pass not found" | Pass |
| 11 | Update pass (key unchanged) | Normal | 3 -> 30 | Name and seat changed | "Boarding pass updated", name "Mona_adel" (fixName), seat 16A | Pass |
| 12 | Update to a seat that is taken | Edge | 3 -> 12A | Refused | "This seat is taken on this flight" | Pass |
| 13 | Delete leaf, node with 2 children, root | Edge | 4 -> 20, 70, 50 | Inorder still sorted 30,40,60,99 and Total = 4 | "Boarding pass deleted" 3 times, inorder 30,40,60,99, but "Total boarding passes: 6" | Fail |
| 14 | Delete missing pass | Edge | 4 -> 500 | "Boarding pass not found" | "Boarding pass not found" | Pass |
| 15 | Display flights when list is empty | Edge | 9 | "No flights recorded" | "No flights recorded" | Pass |
| 16 | Sort when list is empty | Edge | 10 | "No flights recorded" | "No flights recorded" | Pass |
| 17 | Search flight when list is empty | Edge | 8 -> 1 | "Flight not found" | "Flight not found" | Pass |
| 18 | Search by slot when list is empty | Edge | 11 -> 9 | "No flight in slot 9" | "No flight in slot 9" | Pass |
| 19 | Add flight | Normal | 6 -> 10, MS100, Dubai, A1, 9 | "Flight added" | "Flight added" | Pass |
| 20 | Duplicate record ID | Edge | 6 -> 10 | Refused | "Wrong or used record ID" | Pass |
| 21 | Duplicate flight number (lowercase ms100) | Edge | 6 -> 11, ms100 | "This flight number already exists" | "This flight number already exists" | Pass |
| 22 | Gate busy at the same slot | Edge | 6 -> gate A1 slot 9 | "This gate is taken at this slot" | "This gate is taken at this slot" | Pass |
| 23 | Slot out of range | Edge | 6 -> slot 25 | "Slot must be from 0 to 23" | "Slot must be from 0 to 23" | Pass |
| 24 | Two flights in the same slot, different gates | Normal | 6 -> A1 slot 9, B1 slot 9 | Both added | "Flight added" for both | Pass |
| 25 | Bubble Sort by slot | Normal | 10 | Slot 7, then the two slot-9 flights in entry order, then 12 | Records 11, 10, 13, 12 | Pass |
| 26 | Binary Search by slot found / not found | Normal / Edge | 11 -> 9, 11 -> 5 | Both slot-9 flights / "No flight" | Records 10 and 13 shown / "No flight in slot 5" | Pass |
| 27 | Search flight found / not found | Normal / Edge | 8 -> 10, 8 -> 99 | Shown / "Flight not found" | Record 10 shown / "Flight not found" | Pass |
| 28 | Delete flight that has a boarding pass | Edge | 7 -> 10 | Refused | "Boarding passes exist for this flight, delete them first" | Pass |
| 29 | Delete flight, then delete again | Normal / Edge | 7 -> 11 twice | Deleted / "not found" | "Flight deleted" / "Flight not found" | Pass |
| 30 | Summary counts | Normal | 18 | Counts of all 4 structures | Boarding passes 1, Boarded 0, Flights 3, Waiting 0, Corrections 0 | Pass |
| 31 | Board next when queue is empty | Edge | 13 | "Queue is Empty" | "Queue is Empty" | Pass |
| 32 | Display queue when empty | Edge | 14 | "Queue is Empty" | "Queue is Empty" | Pass |
| 33 | Passenger arrives with unknown pass | Edge | 12 -> 99 | "Boarding pass not found" | "Boarding pass not found" | Pass |
| 34 | Same passenger arrives twice | Edge | 12 -> 1 twice | "already waiting" | "Passenger is already waiting" | Pass |
| 35 | Queue full (5 seats) | Edge | 12 -> 6th passenger | "Queue is Full" | "Queue is Full" | Pass |
| 36 | Delete pass while passenger is waiting | Edge | 4 -> 1 | Refused | "Passenger is waiting in the queue, cannot delete" | Pass |
| 37 | FIFO order + circular wraparound | Normal | 13, 13, 12 -> 6, 14 | 1 then 2 boarded; queue 3 4 5 6 | Pass 1 then 2 boarded; "Front -> 3 4 5 6 <- Rear" | Pass |
| 38 | Boarded passenger arrives again | Edge | 12 -> 1 | Refused | "Passenger already boarded" | Pass |
| 39 | Summary shows next passenger | Normal | 18 | Boarded 3, Waiting 3, next 4 | Boarded 3, Waiting 3, Corrections 3, Next passenger 4 | Pass |
| 40 | Undo / history when stack is empty | Edge | 16, 17 | "Nothing to undo" / "History is empty" | "Nothing to undo" / "History is empty" | Pass |
| 41 | Display history (top first) | Normal | 17 | Newest action on top, count shown | "Board pass 2", "Board pass 1", "Corrections: 2 of 10" | Pass |
| 42 | Cancel boarding | Normal | 15 -> 1 | Cancelled, action added | "Boarding cancelled", history 3 of 10 with Cancel on top | Pass |
| 43 | Undo cancel (LIFO) | Normal | 16 | Passenger boarded again | "Ahmed is boarded again" | Pass |
| 44 | Undo boarding | Normal | 16 | Passenger back at the front of the queue | "Mona is back at the front of the queue", queue shows 2 | Pass |
| 45 | Undo until empty | Edge | 16, 16 | Last undo works, then nothing | "Ahmed is back at the front of the queue", then "Nothing to undo" | Pass |
| 46 | Undo refused: passenger state changed | Edge | 15 -> 1, 12 -> 1, 16 | Refused, action removed from history | "Cannot undo, the passenger state changed" + "This correction is removed from the history" | Pass |
| 47 | Undo refused: queue is full | Edge | 13, 12 -> 6, 16 | Refused, action removed from history | "Cannot undo, the queue is full" + "This correction is removed from the history" | Pass |
| 48 | Cancel boarding for passenger who has not boarded | Edge | 15 -> 1 | Refused | "Passenger has not boarded" | Pass |
| 49 | Cancel boarding for unknown pass | Edge | 15 -> 999 | Refused | "Boarding pass not found" | Pass |
| 50 | History stack full (10) | Edge | 12 / 13 eleven times | 11th boarding works, oldest action removed, history 10/10 | "History is full, the oldest correction is removed", "Corrections: 10 of 10" (pass 11 .. 2) | Pass |
| 51 | Summary on an empty system | Edge | 18 | All zeros | Boarding passes 0, Boarded 0, Flights 0, Waiting 0, Corrections 0 | Pass |
| 52 | Invalid menu choice / letters | Edge | 99, x | "Invalid Choice" / "Invalid input" | "Invalid Choice" / "Invalid input, enter a number" | Pass |
| 53 | Full workflow: add flights -> add passes -> sort -> arrive -> board | Normal | test6 | All steps work together | All steps done, sort shows slot 6 before slot 14 | Pass |
| 54 | Delete a boarded passenger | Edge | 4 -> 200 | Refused | "Passenger already boarded, cancel boarding first" | Pass |
| 55 | Cancel boarding, then delete the pass | Normal | 15 -> 200, 4 -> 200 | Both work | "Boarding cancelled", "Boarding pass deleted" | Pass |
| 56 | Delete flight after its passes are gone | Normal | 7 -> 2 | "Flight deleted" | "Flight deleted" | Pass |
| 57 | Summary counts after workflow | Normal | 18 | Passes 1, Boarded 1, Flights 2, Waiting 0, Corrections 1 | Same | Pass |
| 58 | Exit | Normal | 0 | "Goodbye" | "Goodbye" | Pass |
| 59 | Number with letters after it | Edge | menu -> 18abc | Whole line refused, nothing runs | "Invalid input, enter a number", summary runs only after 18 | Pass |
| 60 | Decimal / two numbers / spaces after number | Edge | 18.5, 1 2, "18   " | 18.5 and 1 2 refused, 18 with spaces accepted | 18.5 and 1 2: "Invalid input"; "18   ": summary shown | Pass |
| 61 | Integer overflow | Edge | 99999999999 | Refused, asks again | "Invalid input, enter a number" | Pass |
| 62 | ID with letters | Edge | 1 -> 5x | Refused, asks again | "Invalid input, enter a number", then name asked | Pass |
| 63 | Name with two words | Edge | 1 -> "Ali Hassan" | Refused | "Please enter one word only" | Pass |
| 64 | Flight number with a space | Edge | 1 -> "MS 100" | Refused | "Please enter one word only" | Pass |
| 65 | Seat with a space | Edge | 1 -> "12 A" | Refused | "Please enter one word only" | Pass |
| 66 | Lowercase flight number and seat | Normal | 1 -> ms100, 12a | Saved as MS100 / 12A | Pass added, later shown as Flight: MS100 | Pass |
| 67 | Same seat in other letter case | Edge | 1 -> seat 12A again | "This seat is taken on this flight" | "This seat is taken on this flight" | Pass |
| 68 | Update with two-word name | Edge | 3 -> "Ali Samy" | Refused, data not changed | "Please enter one word only", pass still "Ali" | Pass |
| 69 | Update seat in lowercase | Normal | 3 -> 13a | Saved as 13A | Seat: 13A | Pass |
| 70 | Destination with two words | Edge | 6 -> "New York" | Refused | "Please enter one word only" | Pass |
| 71 | Slot 3.5 | Edge | 6 -> slot 3.5 | Refused, asks again | "Invalid input", then added in slot 3 | Pass |
| 72 | Destination and gate saved in one form | Normal | 6 -> dUbAi, b2 | Saved as Dubai / B2 | To: Dubai  Gate: B2 | Pass |
| 73 | Input ends without 0 (EOF) | Edge | file ends with 18abc | Program exits safely | "Goodbye" | Pass |
| 74 | Pass ID reuse after board + cancel + delete (Ali -> Omar) | Edge | test8 part A | Undo does not touch the new pass | "History is empty" after delete, "Nothing to undo" | Pass |
| 75 | History shows the updated name and seat | Edge | 3 -> 2, 17 | Old actions use the new data | "Board pass 2 (Mona_adel, ..., seat 2B)" | Pass |
| 76 | Delete after cancel clears that pass from history (part B) | Edge | test8 part B | No old action for the pass | "History is empty" | Pass |
| 77 | History cleanup: several actions of one pass | Edge | delete pass 3 | 2 actions removed, order kept | "Corrections: 2 of 10" (pass 5, then pass 4) | Pass |
| 78 | History cleanup: two more actions of one pass | Edge | delete pass 4 | 2 actions removed | "Corrections: 2 of 10" (cancel 5, board 5) | Pass |
| 79 | History cleanup: all actions | Edge | delete pass 5 | History empty | "History is empty", "Corrections in history: 0" | Pass |
| 80 | 100 flights | Normal | 6 x 100 | All added | "Flights: 100" in summary | Pass |
| 81 | 101st flight | Edge | 6 | Refused before asking anything | "Flight list is full (100 flights)" | Pass |
| 82 | Search slot with 10 flights | Normal | 11 -> 3 | All 10 shown | 10 flights (F004 .. F094, gates A1 .. J1) | Pass |
| 83 | Search slot with no flight | Edge | 11 -> 23 | "No flight in slot 23" | "No flight in slot 23" | Pass |
| 84 | Queue full makes no change | Edge | 12 -> 6th passenger | Refused, queue still 5 | "Queue is Full", "Waiting passengers: 5 of 5" | Pass |
| 85 | Summary after limits | Normal | 18 | Counts match | Boarding passes 6, Boarded 0, Flights 100, Waiting 5, Next passenger 1 | Pass |
| 86 | Delete node with 2 children when its successor is boarded: Boarded count | Edge | 12 -> 60, 13, 4 -> 50, 18 | Boarded stays 1 | "Boarded: 0" | Fail |
| 87 | Same case: Total boarding passes | Edge | 4 -> 50, 5 | Total = 3 (3 nodes in the tree) | "Total boarding passes: 4" | Fail |
| 88 | Same case: undo the boarding of the moved pass | Edge | 16 | "Hana is back at the front of the queue" | "Cannot undo, this passenger is not boarded now" | Fail |

Test files: test1 = 1-14, test2 = 15-30, test3 = 31-39, test4 = 40-49, test5 = 50-50, test6 = 51-58, test7 = 59-73, test8 = 74-79, test9 = 80-85, test10 = 86-88.

**Failed tests (3 bugs in `deletePass`):**

1. `passCount++` inside the two-children case is wrong. The recursive delete already does `passCount--`, so the count stays one too high for every node deleted with two children (tests 13 and the 2nd row of test10).
2. When the successor's data is copied into the node, the `boarded` flag is not copied. A boarded passenger becomes not boarded after another pass is deleted (test10).
3. Because of 2, the old `Board` action in the history can no longer be undone ("Cannot undo, this passenger is not boarded now").

Not testable from the menu: `popCorrection()` / `peekCorrection()` on an empty stack (undo checks `isCorrEmpty()` first, so the underflow message is only a safety check), the message "Boarding pass ID already exists" in `insertPass` (addPass checks the ID first), and the case where the passenger is not boarded for a `Board` undo, which can only happen through bug 2.
