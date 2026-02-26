#!/usr/bin/env python

import random # for seed, random
import sys    # for stdout





################################### TEST PART ##################################
################################################################################

# Tests align strands and scores
# Parameters types:
#    score          =  int   example: -6
#    plusScores     = string example: "  1   1  1"
#    minusScores    = string example: "22 111 11 "
#    strandAligned1 = string example: "  CAAGTCGC"
#    strandAligned2 = string example: "ATCCCATTAC"
#
#   Note: all strings must have same lengthz
def test(score, plusScores, minusScores, strandAligned1, strandAligned2):
    print("\n>>>>>>START TEST<<<<<<")

    if testStrands(score, plusScores, minusScores, strandAligned1, strandAligned2):
        sys.stdout.write(">>>>>>>Test SUCCESS:")
        sys.stdout.write("\n\t\t" + "Score: "+str(score))
        sys.stdout.write("\n\t\t+ " + plusScores)
        sys.stdout.write("\n\t\t  " + strandAligned1)
        sys.stdout.write("\n\t\t  " + strandAligned2)
        sys.stdout.write("\n\t\t- " + minusScores)
        sys.stdout.write("\n\n")
    else:
        sys.stdout.write("\t>>>>!!!Test FAILED\n\n")


# converts character score to int
def testScoreToInt(score):
    if score == ' ':
        return 0
    return int(score)


# computes sum of scores
def testSumScore(scores):
    result = 0
    for ch in scores:
        result += testScoreToInt(ch)
    return result


# test each characters and scores
def testValidateEach(ch1, ch2, plusScore, minusScore):
    if ch1 == ' ' or ch2 == ' ':
        return plusScore == 0 and minusScore == 2
    if ch1 == ch2:
        return plusScore == 1 and minusScore == 0
    return plusScore == 0 and minusScore == 1


# test and validates strands
def testStrands(score, plusScores, minusScores, strandAligned1, strandAligned2):
    if len(plusScores) != len(minusScores) or len(minusScores) != len(strandAligned1) or len(strandAligned1) != len(
            strandAligned2):
        sys.stdout.write("Length mismatch! \n")
        return False

    if len(plusScores) == 0:
        sys.stdout.write("Length is Zero! \n")
        return False

    if testSumScore(plusScores) - testSumScore(minusScores) != score:
        sys.stdout.write("Score mismatch to score strings! TEST FAILED!\n")
        return False
    for i in range(len(plusScores)):
        if not testValidateEach(strandAligned1[i], strandAligned2[i], testScoreToInt(plusScores[i]),
                                testScoreToInt(minusScores[i])):
            sys.stdout.write("Invalid scores for position " + str(i) + ":\n")
            sys.stdout.write("\t char1: " + strandAligned1[i] + " char2: " +
                             strandAligned2[i] + " +" + str(testScoreToInt(plusScores[i])) + " -" +
                             str(testScoreToInt(minusScores[i])) + "\n")
            return False

    return True

######################## END OF TEST PART ######################################
################################################################################

def findOptimalAlignment(strand1, strand2):
    memo = {}

    def helper(strand1, strand2):
        key = (strand1, strand2)
        if key in memo:
            return memo[key]

        if len(strand1) == 0:
            result = {
                'score': len(strand2) * -2,
                'strand1': ' ' * len(strand2),
                'strand2': strand2
            }
            memo[key] = result
            return result

        if len(strand2) == 0:
            result = {
                'score': len(strand1) * -2,
                'strand1': strand1,
                'strand2': ' ' * len(strand1)
            }
            memo[key] = result
            return result

        bestWith = helper(strand1[1:], strand2[1:])
        
        if strand1[0] == strand2[0]:
            result = {
                'score': bestWith['score'] + 1,
                'strand1': strand1[0] + bestWith['strand1'],
                'strand2': strand2[0] + bestWith['strand2']
            }
            memo[key] = result
            return result

        best = {
            'score': bestWith['score'] - 1,
            'strand1': strand1[0] + bestWith['strand1'],
            'strand2': strand2[0] + bestWith['strand2']
        }



        bestWithout = helper(strand1, strand2[1:])
        alignWithSpace1 = {
            'score': bestWithout['score'] - 2,
            'strand1': ' ' + bestWithout['strand1'],
            'strand2': strand2[0] + bestWithout['strand2']
        }

        if alignWithSpace1['score'] > best['score']:
            best = alignWithSpace1

        bestWithout = helper(strand1[1:], strand2)
        alignWithSpace2 = {
            'score': bestWithout['score'] - 2,
            'strand1': strand1[0] + bestWithout['strand1'],
            'strand2': ' ' + bestWithout['strand2']
        }

        if alignWithSpace2['score'] > best['score']:
            best = alignWithSpace2

        memo[key] = best
        return best

    return helper(strand1, strand2)

def scores(strand1, strand2):
    plusScores = ""
    minusScores = ""
    
    for base1, base2 in zip(strand1, strand2):
        if base1 == ' ' or base2 == ' ':
            plusScores += " "
            minusScores += "2"
        elif base1 == base2:
            minusScores += " "
            plusScores += "1"
        else:
            minusScores += "1"
            plusScores += " "
            
    return plusScores, minusScores


def printAlignment(alignment, out=sys.stdout):
    plusScores, minusScores = scores(alignment['strand1'], alignment['strand2'])
    
    out.write("Optimal alignment score is " + str(alignment['score']) + "\n")
    out.write("+ " + plusScores + "\n")
    out.write("  " + alignment['strand1'] + "\n")
    out.write("  " + alignment['strand2'] + "\n")
    out.write("- " + minusScores + "\n")
    
    return (alignment['score'], plusScores, minusScores, 
            alignment['strand1'], alignment['strand2'])


def generateRandomDNAStrand(minlength, maxlength):
    assert minlength > 0, \
           "Minimum length passed to generateRandomDNAStrand" \
           "must be a positive number"
    assert maxlength >= minlength, \
           "Maximum length passed to generateRandomDNAStrand must be at " \
           "as large as the specified minimum length"
    strand = ""
    length = random.choice(xrange(minlength, maxlength + 1))
    bases = ['A', 'T', 'G', 'C']
    for i in xrange(0, length):
        strand += random.choice(bases)
    return strand


def main():
    test(-4,
        "  11 1 1 11 ",
        "12  2 2 1  2",
        "G ATCG GCAT ",
        "CAAT GTGAATC")
    while True:
        sys.stdout.write("Generate random DNA strands? ")
        answer = sys.stdin.readline()
        if answer == "no\n": 
            break
            
        strand1 = generateRandomDNAStrand(1, 200)
        strand2 = generateRandomDNAStrand(1, 200)
        sys.stdout.write("Aligning these two strands: " + strand1 + "\n")
        sys.stdout.write("                            " + strand2 + "\n")
        
        result = findOptimalAlignment(strand1, strand2)
        test_values = printAlignment(result)
        test(*test_values)

if __name__ == "__main__":
  main()
