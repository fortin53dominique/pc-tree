# Tests of the Julia interface to the PC-tree library.
# Needs libPQTree (pq_tree/build or ENV["PQTree"]) and the packages CxxWrap and Combinatorics:
#   julia --project=pq_tree/test pq_tree/test/runtests.jl
using Test
include(joinpath(@__DIR__, "..", "src", "pq_tree.jl"))
using .pq_tree
using CxxWrap
using Combinatorics: permutations

# consecutive leaves in a linear order
isconsecutive(perm, set) = (pos = sort([findfirst(==(x), perm) for x in set]); pos[end] - pos[1] == length(set) - 1)

@testset "pq_tree" begin
    @testset "trivial PQTree($n)" for n in 2:6
        t = PQTree(n)
        @test isTrivial(t)
        @test LeafCount(t) == n + 1          # n leaves plus the dummy leaf
        @test pq_tree.orders(t) == factorial(n)
        perms = [Vector{Int}(p) for p in t]
        @test length(perms) == factorial(n)
        @test allunique(perms)
        @test all(p -> sort(p) == 1:n, perms)
    end

    @testset "makeConsecutive" begin
        t = PQTree(6)
        @test makeConsecutive(t, vec32([1, 2, 3]))
        @test !isTrivial(t)
        @test pq_tree.orders(t) == factorial(3) * factorial(4)
        perms = [Vector{Int}(p) for p in t]
        @test length(perms) == pq_tree.orders(t)
        @test allunique(perms)
        @test all(p -> isconsecutive(p, [1, 2, 3]), perms)

        @test makeConsecutive(t, vec32([3, 4]))
        perms = [Vector{Int}(p) for p in t]
        @test length(perms) == pq_tree.orders(t)
        @test all(p -> isconsecutive(p, [1, 2, 3]) && isconsecutive(p, [3, 4]), perms)
    end

    @testset "copy is deep" begin
        t = PQTree(5)
        @test makeConsecutive(t, vec32([1, 2]))
        c = copy(t)
        @test pq_tree.orders(c) == pq_tree.orders(t)
        @test makeConsecutive(c, vec32([3, 4]))
        @test pq_tree.orders(c) < pq_tree.orders(t)     # t is not changed by constraints on c
        @test checkValid(t) && checkValid(c)
        @test length(collect(t)) == pq_tree.orders(t)
    end

    @testset "PQTree from string" begin
        t = PQTree("0:(14:[15:(6, 5), 4, 3, 2, 1], 10, 9, 8, 7)", 3)
        @test checkValid(t)
        perms = [Vector{Int}(p) for p in t]
        @test length(perms) == pq_tree.orders(t)
        @test allunique(perms)
    end

    @testset "queries without enumeration" begin
        setVerbose(false)
        for n in (5, 20, 25)
            @test orders_big(PQTree(n)) == factorial(big(n))     # orders(t) overflows beyond 20
        end
        t = PQTree(6)
        @test makeConsecutive(t, vec32([1, 2, 3]))
        @test makeConsecutive(t, vec32([3, 4]))
        @test orders_big(t) == pq_tree.orders(t)
        perms = [Vector{Int}(p) for p in t]
        @test all(p -> isadmitted(t, p), perms)
        @test count(p -> isadmitted(t, p), collect(permutations(1:6))) == pq_tree.orders(t)
        @test !isadmitted(t, [1, 2, 3])                          # not a permutation of 1:6

        # equality does not depend on the order of the constraints
        t1 = PQTree(5); makeConsecutive(t1, vec32([1, 2])); makeConsecutive(t1, vec32([2, 3]))
        t2 = PQTree(5); makeConsecutive(t2, vec32([2, 3])); makeConsecutive(t2, vec32([1, 2]))
        t3 = PQTree(5); makeConsecutive(t3, vec32([1, 3]))
        @test sametree(t1, t2) && !sametree(t1, t3)

        # inclusion of the sets of orders
        t4 = copy(t1); @test makeConsecutive(t4, vec32([4, 5]))
        @test issubtree(t4, t1) && !issubtree(t1, t4)
        @test issubtree(t1, t2) && issubtree(t2, t1)
        @test issubtree(t1, PQTree(5))

        # the restrictions of a tree rebuild it
        r = PQTree(6)
        for S in restrictions(t)
            @test makeConsecutive(r, vec32(S))
        end
        @test sametree(r, t)
    end

    @testset "Robinson dissimilarities" begin
        @test isRobinson([0 1 2; 1 0 1; 2 1 0])
        @test !isRobinson([0 3 1 4; 3 0 1 2; 1 1 0 1; 4 2 1 0])
        # violation only in the last column (d(1,3) < d(1,2)): was missed when the loop stopped at n-1
        @test !isRobinson([0 2 1; 2 0 1; 1 1 0])
        @test !isRobinson([0 1 2 1; 1 0 1 2; 2 1 0 1; 1 2 1 0])   # circular, not Robinson
        @test isRobinson([0 1 2 3; 1 0 1 2; 2 1 0 1; 3 2 1 0])
    end
end
