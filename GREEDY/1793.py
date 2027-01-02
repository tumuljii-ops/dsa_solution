class Solution:
    def maximumScore(self, nums: list[int], k: int) -> int:

        if len(nums)==1:
            return nums[0]

        i=k
        j=k

        n=len(nums)-1
        minimum=nums[i]
        score=0

        while i>0 or j<n:

            if i==0:
                j=j+1
            elif j==n:
                i=i-1
            elif nums[i-1]>=nums[j+1]:
                i=i-1
            else:
                j=j+1
            
            minimum=min(minimum,nums[i],nums[j])
            score=max(score,minimum*(j-i+1))
        
        return score



        