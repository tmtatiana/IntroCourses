# Tatiana Madeam
# Program 10: Tracker
# COP2500C
# 07 April 2024

# Daily Activity
# Actions: Tracks user accomplishments for the day and adds into collection
# Inputs: daily_goals dictionary as parameter
#           user enters categories and values they targeted that day
# Outputs: returns daily_goals dictionary with the goals achieved that day
def daily_activity(daily_dictionary):
    
    # Opening prompt
    print("Enter your data with the category and measurement.")
    print("Type 'done' when done for today.")
    dayCateg = input("Enter category:\n")
    
    while dayCateg != "done":
        measurement = int(input("Enter value:\n"))
        # Multiple entries for one category
        if dayCateg in daily_dictionary:
            see_duplicates(daily_dictionary, dayCateg, measurement)
        else:
            daily_dictionary[dayCateg] = measurement
        dayCateg = input("Enter category:\n")
        
    return daily_dictionary


# See Duplicates
# Actions: Sees if entry repeats a category already mentioned in daily_goals
# Inputs: daily_goals dictionary, category variable, and measurement variable
#           as parameters
# Output: returns daily_goals dictionary
def see_duplicates(daily_dictionary, category, measurement):

    print("You have a value for ", category, ".", sep="")
    addChoice = int(input("Do you want to (1) Add to "+category+
                      ", or (2) Replace "+category+"?\n"))
    if addChoice == 1:
        daily_dictionary[category] += measurement
    else:
        daily_dictionary[category] = measurement

    return daily_dictionary

# Goals Met
# Actions: calculates how many times weekly goals were reached
# Inputs: daily_goals dictionary, goals_categories dictionary as parameters
# Outputs: returns 1 if all goals were met that day
#           or returns 0 if not all goals met on given day day
def goals_met(daily_dictionary, weekly_dictionary):

    # length counts how many keys in daily to use as range
    length = len(daily_dictionary.keys())
    # met is a counter for how often one goal entry is met
    met = 0

    # if no goals entered that day return 0 if theres entries proceed w code
    if length == 0:
        return 0
    else:
        for checkgoal in daily_dictionary:
            if checkgoal not in weekly_dictionary:
                continue
            else:
                if daily_dictionary[checkgoal] >= weekly_dictionary[checkgoal]:
                    met += 1

    # check if user met each goal from the weekly collection
    weekLength = len(weekly_dictionary.keys())
    if met == weekLength:
        return 1
    else:
        return 0

# Main
def main():
    goal_categories = {}
    daily_goals = {}
    
    # Beginning prompt
    print("Set your goals for the week!")

    for weeklies in range(3):
        # User inputs 3 weekly health goals
        category = input("Enter a category for your goal:\n")
        target = int(input("Enter your target for "+category+":\n"))
        goal_categories[category] = target

    meetGoals = 0
    weekdays = ["Monday", "Tuesday", "Wednesday", "Thursday", "Friday",
                "Saturday", "Sunday"]
    
    for day in weekdays:
        if day != "Friday":
            print("\nIt's", day)
        else:
            print("\nIt's Friday - Happy Friday!")
            
        daily_goals = daily_activity(daily_goals)
        meetGoals += goals_met(daily_goals, goal_categories)
        daily_goals = {}

    print("\nYou hit your goals", meetGoals, "times this week!")

main()
