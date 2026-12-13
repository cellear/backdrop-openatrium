@api
Feature: Discussions
  In order to talk things over with my team
  As a space member
  I need to post discussions and reply to them

  Background:
    Given users:
      | name     | mail                 |
      | oa_alice | oa_alice@example.com |
      | oa_bob   | oa_bob@example.com   |
    And spaces:
      | title      | visibility |
      | Lunch Club | private    |
    And "oa_alice" is a member of the space "Lunch Club"
    And "oa_bob" is a member of the space "Lunch Club"

  Scenario: A member starts a discussion
    Given I am logged in as "oa_alice"
    When I visit the node "Lunch Club"
    And I visit "node/add/oa-discussion-post"
    And I fill in "Title" with "Where to eat?"
    And I fill in "Body" with "Pizza or sushi this Friday?"
    And I press "Publish"
    Then I should see "Discussion Post Where to eat? has been created."
    And I should see "Pizza or sushi this Friday?"
    And I should see "New Reply"

  Scenario: Another member replies to a discussion
    Given content in spaces:
      | type               | title         | space      | author   | body                        |
      | oa_discussion_post | Where to eat? | Lunch Club | oa_alice | Pizza or sushi this Friday? |
    And I am logged in as "oa_bob"
    When I visit the node "Where to eat?"
    And I fill in "comment_body[und][0][value]" with "Sushi, please."
    And I press "Save"
    Then I should see "Sushi, please."
    And I should see "Pizza or sushi this Friday?"

  Scenario: The discussion section lists topics
    Given the "Discussion Section" section "Talk" in "Lunch Club"
    And content in spaces:
      | type               | title           | space      | section | author   |
      | oa_discussion_post | Friday plans    | Lunch Club | Talk    | oa_alice |
    And I am logged in as "oa_bob"
    When I visit the node "Talk"
    Then I should see "Friday plans"
