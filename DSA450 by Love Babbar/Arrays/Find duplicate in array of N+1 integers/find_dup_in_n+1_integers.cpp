// Floyd's cycle detection (tortoise and hare), reused for duplicate-finding: treat `nums` as a
// linked list where the "next" pointer from index i is nums[i]. Since every value is in [1, n] and
// there are n+1 elements, at least one value must repeat — meaning at least two indices point to
// the same "next" index, which is exactly what creates a cycle in this implicit linked list. The
// duplicate value is the node where that cycle begins.
class Solution {
public:
    int findDuplicate(vector<int>& nums) {
        int slow = nums[0];
        int fast = nums[0];

        // Phase 1: advance slow by 1 step and fast by 2 steps until they meet somewhere inside the
        // cycle (guaranteed to happen, same reasoning as classic cycle detection in a linked list)
        do {
            slow = nums[slow];
            fast = nums[nums[fast]];
        } while(slow != fast);

        //put fast back at the first place
        fast = nums[0];

        // Phase 2: move both pointers one step at a time from here; they meet exactly at the start
        // of the cycle, which is the duplicated value (the classic Floyd's algorithm guarantee: the
        // distance from the start to the cycle entry equals the distance from the meeting point to
        // the cycle entry, going around the cycle)
        while(fast != slow) {
            slow = nums[slow];
            fast = nums[fast];
        }

        return slow;
    }
};