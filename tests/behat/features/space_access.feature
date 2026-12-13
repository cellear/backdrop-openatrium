@api
Feature: Space visibility and access
  In order to keep a team's work private
  As a space member
  I need private spaces and their content to be hidden from non-members

  Background:
    Given users:
      | name      | mail                  |
      | oa_member | oa_member@example.com |
      | oa_other  | oa_other@example.com  |
    And spaces:
      | title          | visibility |
      | Open Space     | public     |
      | Closed Space   | private    |
    And "oa_member" is a member of the space "Closed Space"
    And content in spaces:
      | type               | title             | space        | body                 |
      | oa_discussion_post | Private plans     | Closed Space | Only members see me. |
      | oa_discussion_post | Public plans      | Open Space   | Everyone sees me.    |

  Scenario: A member can see a private space and its content
    Given I am logged in as "oa_member"
    When I visit the node "Closed Space"
    Then the response status code should be 200
    And I should see "Closed Space"
    When I visit the node "Private plans"
    Then the response status code should be 200
    And I should see "Only members see me."

  Scenario: A non-member cannot see a private space or its content
    Given I am logged in as "oa_other"
    When I visit the node "Closed Space"
    Then the response status code should be 403
    When I visit the node "Private plans"
    Then the response status code should be 403
    And I should not see "Only members see me."

  Scenario: Anyone logged in can see a public space and its content
    Given I am logged in as "oa_other"
    When I visit the node "Open Space"
    Then the response status code should be 200
    When I visit the node "Public plans"
    Then the response status code should be 200
    And I should see "Everyone sees me."

  Scenario: Private content does not leak into listings
    Given I am logged in as "oa_other"
    When I visit "user"
    And I visit "spaces"
    Then I should see "Open Space"
    And I should not see "Closed Space"
