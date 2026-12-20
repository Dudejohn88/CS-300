# CS-300
Analysis and Design

What was the problem you were solving in the projects for this course?
The advisors at ABCU needed a way to load course data from a file and quickly look up courses or print a full sorted list. The goal was to design and then code a simple advising tool that could do both.

How did you approach the problem? Consider why data structures are important to understand.
I started with pseudocode for three different data structures so I could see the tradeoffs before writing code. Vectors are simple but search is slow. Hash tables are fast for lookups but do not stay sorted. Binary search trees keep things ordered while still giving decent search speed. Understanding those differences made it clear which structure fit the job.

How did you overcome any roadblocks you encountered while going through the activities or project?
The biggest issues were getting the recursive tree functions right and making sure edge cases like empty trees, missing files, and bad input were handled. I tested with the small CSV first, fixed the cases that failed, then retested. The feedback on earlier milestones also helped me add clearer prerequisite handling and invalid menu checks.

How has your work on this project expanded your approach to designing software and developing programs?
I now plan the data structure first instead of jumping straight into code. Writing the pseudocode and comparing runtimes before implementing made the final program cleaner and easier to reason about.

How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?
I break the work into smaller functions with clear names and add short comments where the logic is not obvious. I also check for bad input early so the rest of the code does not have to handle broken data. That makes it easier to change one part later without breaking everything else.
