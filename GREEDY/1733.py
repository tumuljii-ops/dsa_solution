class Solution:
    def minimumTeachings(self, n: int, languages: list[list[int]], friendships: list[list[int]]) -> int:
        mat = [[False] * (n + 1) for _ in range(len(languages) + 1)]

        for i in range(len(languages)):
            for j in range(len(languages[i])):
                num = languages[i][j]
                mat[i + 1][num] = True

        # Step 1: Collect only users stuck in friendships with no common language
        need_teach = set()
        for x, y in friendships:
            has_common = False
            for k in range(1, n + 1):
                if mat[x][k] and mat[y][k]:
                    has_common = True
                    break
            if not has_common:
                need_teach.add(x)
                need_teach.add(y)

        if not need_teach:
            return 0

        # Step 2: Reuse your language-counting idea, scoped to need_teach
        max_known = 0
        for lang in range(1, n + 1):
            known_count = 0
            for user in need_teach:
                if mat[user][lang]:
                    known_count += 1
            if known_count > max_known:
                max_known = known_count

        # Step 3: Teach the chosen language only to conflicted users who don't know it
        return len(need_teach) - max_known