; Dynamic assembly: verified against ROM words, execution counts pooled across traces.
; Labels are assigned by analysis, not original HP symbols.
; 11 cases; 10390 normal instruction fetches; 721 unique addresses.
; Non-observed addresses are NOT proven to be data.
; Source trace IDs: sqrt0.02, sqrt0.25, sqrt0, sqrt10, sqrt12345, sqrt2-, sqrt2, sqrt20, sqrt4, sqrt9, sqrt99

SQRT_FINALIZE:
0F04: 35C      PT= 12                    ; hits=  10, cases=10, next=0F05(10)
    ; Finalization: round mantissa and reconstruct exponent.
0F05: 10E      A=C W                     ; hits=  10, cases=10, next=0F06(10)
0F06: 1E6      C=C+C X                   ; hits=  10, cases=10, next=0F07(10)
0F07: 06B      JNC 0F14                  ; hits=  10, cases=10, next=0F08(1), 0F14(9)
0F08: 23A      C=C+1 M                   ; hits=   1, cases= 1, next=0F09(1)
    ; Increment mantissa on rounding path.
0F09: 05B      JNC 0F14                  ; hits=   1, cases= 1, next=0F14(1)
0F0D: 0DE      C=B S                     ; hits=  10, cases=10, next=0F0E(10)
    ; Restore sign field from B.
0F0E: 06E      AB EX W                   ; hits=  10, cases=10, next=0F0F(10)
0F0F: 2FA      ? C<>0 M                  ; hits=  10, cases=10, next=0F10(10)
0F10: 360      ? C RTN                   ; hits=  10, cases=10, next=0096(9), 0F11(1)
    ; Return for nonzero mantissa.
0F11: 04E      C=0 W                     ; hits=   1, cases= 1, next=0F12(1)
    ; Canonicalize zero.
0F12: 01E      A=0 S                     ; hits=   1, cases= 1, next=0F13(1)
0F13: 3E0      RTN                       ; hits=   1, cases= 1, next=0096(1)
0F14: 0C6      C=B X                     ; hits=  10, cases=10, next=0F15(10)
0F15: 3C3      JNC 0F0D                  ; hits=  10, cases=10, next=0F0D(10)

SQRT_ENTRY:
0FA3: 02E      B=0 W                     ; hits=  11, cases=11, next=0FA4(11)
    ; Entry; C contains input in HP floating decimal representation.
0FA4: 0FA      BC EX M                   ; hits=  11, cases=11, next=0FA5(11)
0FA5: 0AE      AC EX W                   ; hits=  11, cases=11, next=0FA6(11)
0FA6: 17E      A=A+1 S                   ; hits=  11, cases=11, next=0FA7(11)
0FA7: 023      JNC 0FAB                  ; hits=  11, cases=11, next=0FA8(1), 0FAB(10)
    ; Sign test branch: negative input goes to 1385 via 0FA8.

SQRT_NEGATIVE:
0FA8: 39C      PT= 0                     ; hits=   1, cases= 1, next=0FA9(1)
0FA9: 215 04E  ?NC GOTO 1385             ; hits=   1, cases= 1, next=1385(1)

SQRT_NONNEGATIVE:
0FAB: 01E      A=0 S                     ; hits=  10, cases=10, next=0FAC(10)
0FAC: 03E      B=0 S                     ; hits=  10, cases=10, next=0FAD(10)
0FAD: 0CE      C=B W                     ; hits=  10, cases=10, next=0FAE(10)
0FAE: 2EE      ? C<>0 W                  ; hits=  10, cases=10, next=0FAF(10)

SQRT_ZERO_OR_FINISH:
0FAF: 011 03E  ?NC GOTO 0F04             ; hits=  19, cases=10, next=0F04(10), 0FB1(9)
    ; Zero input or completed digit loop transfers to finalization.

SQRT_PREPARE:
0FB1: 06E      AB EX W                   ; hits=   9, cases= 9, next=0FB2(9)
0FB2: 1EE      C=C+C W                   ; hits=   9, cases= 9, next=0FB3(9)
    ; Start scaling: C is doubled twice; 0FB4 adds A (factor five).
0FB3: 1EE      C=C+C W                   ; hits=   9, cases= 9, next=0FB4(9)
0FB4: 20E      C=A+C W                   ; hits=   9, cases= 9, next=0FB5(9)
0FB5: 0EE      BC EX W                   ; hits=   9, cases= 9, next=0FB6(9)
0FB6: 05A      C=0 M                     ; hits=   9, cases= 9, next=0FB7(9)
0FB7: 10E      A=C W                     ; hits=   9, cases= 9, next=0FB8(9)
0FB8: 1E6      C=C+C X                   ; hits=   9, cases= 9, next=0FB9(9)
    ; Exponent processing; separate branch for negative exponents.
0FB9: 02B      JNC 0FBE                  ; hits=   9, cases= 9, next=0FBA(2), 0FBE(7)
0FBA: 0AE      AC EX W                   ; hits=   2, cases= 2, next=0FBB(2)
0FBB: 2BA      C=-C-1 M                  ; hits=   2, cases= 2, next=0FBC(2)
0FBC: 10E      A=C W                     ; hits=   2, cases= 2, next=0FBD(2)
0FBD: 1EE      C=C+C W                   ; hits=   2, cases= 2, next=0FBE(2)
0FBE: 1EE      C=C+C W                   ; hits=   9, cases= 9, next=0FBF(9)
0FBF: 14E      A=A+C W                   ; hits=   9, cases= 9, next=0FC0(9)
0FC0: 39C      PT= 0                     ; hits=   9, cases= 9, next=0FC1(9)
0FC1: 342      ? A<>0 P                  ; hits=   9, cases= 9, next=0FC2(9)
0FC2: 017      JC 0FC4                   ; hits=   9, cases= 9, next=0FC3(5), 0FC4(4)
0FC3: 3AE      B SR W                    ; hits=   5, cases= 5, next=0FC4(5)
0FC4: 38E      A SR W                    ; hits=   9, cases= 9, next=0FC5(9)
0FC5: 04E      C=0 W                     ; hits=   9, cases= 9, next=0FC6(9)
0FC6: 06E      AB EX W                   ; hits=   9, cases= 9, next=0FC7(9)
    ; A receives scaled mantissa; C is cleared for trial construction.
0FC7: 2DC      PT= 13                    ; hits=   9, cases= 9, next=0FC8(9)
    ; Initialize pointer to 13.
0FC8: 150      LC 5                      ; hits=   9, cases= 9, next=0FC9(9)
    ; Load literal 5; initial trial is formed by the following shifts.
0FC9: 3CE      C SR W                    ; hits=   9, cases= 9, next=0FCA(9)
0FCA: 04B      JNC 0FD3                  ; hits=   9, cases= 9, next=0FD3(9)

SQRT_INCREMENT_TRIAL:
0FCB: 222      C=C+1 P                   ; hits= 329, cases= 9, next=0FCC(329)
    ; Increment trial at the selected digit.

SQRT_SUBTRACT_TRIAL:
0FCC: 1CE      A=A-C W                   ; hits= 446, cases= 9, next=0FCD(446)
    ; Subtract trial C from remainder A in decimal mode.
0FCD: 3F3      JNC 0FCB                  ; hits= 446, cases= 9, next=0FCB(329), 0FCE(117)
    ; Carry clear: subtraction succeeded; repeat.

SQRT_RESTORE_LAST:
0FCE: 14E      A=A+C W                   ; hits= 117, cases= 9, next=0FCF(117)
    ; Undo first unsuccessful subtraction.
0FCF: 3EE      A SL W                    ; hits= 117, cases= 9, next=0FD0(117)
    ; Shift remainder one decimal digit left.
0FD0: 394      ? PT= 0                   ; hits= 117, cases= 9, next=0FD1(117)
    ; Test whether last digit (pointer 0) has been reached.
0FD1: 2F7      JC 0FAF                   ; hits= 117, cases= 9, next=0FAF(9), 0FD2(108)
0FD2: 3D4      DEC PT                    ; hits= 108, cases= 9, next=0FD3(108)
    ; Advance pointer towards less significant digits.

SQRT_NEXT_DIGIT:
0FD3: 3CA      C SR WP                   ; hits= 117, cases= 9, next=0FD4(117)
    ; Shift trial in field WP (digits 0..selected pointer).
0FD4: 3C3      JNC 0FCC                  ; hits= 117, cases= 9, next=0FCC(117)
